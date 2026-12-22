#include "Hardware/MLX90640/MLX90640.hpp"

#include <array>

#include <esp_log.h>
#include "Thermaller.hpp"
#include <driver/i2c_master.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include "Hardware/MLX90640/MLX90640API.hpp"
#include "Hardware/MLX90640/MLX90640I2CDriver.hpp"

namespace pizda {
	void MLX90640::setup(i2c_master_bus_handle_t* I2CMasterBusHandle) {
		frameMutex = xSemaphoreCreateMutex();

		MLX90640_I2CInit(I2CMasterBusHandle, _slaveAddress, Config::MLX::I2CFrequencyHz);
		// vTaskDelay(pdMS_TO_TICKS(1000));

		// MLX90640_I2CGeneralReset();
		// vTaskDelay(pdMS_TO_TICKS(1000));

		// // Should be 0x1901 at 0x240c
		// // See https://www.sekorm.com/news/93963947.html
		// uint16_t tmp = 0;
		// MLX90640_I2CRead(_slaveAddress, 0x240c, 1, &tmp);
		// ESP_LOGI(_logTag, "buffer: %d", tmp);
		//
		// // Restoring original value
		// vTaskDelay(pdMS_TO_TICKS(1000));
		// MLX90640_I2CWrite(_slaveAddress, 0x240c, 0x1901);
		// vTaskDelay(pdMS_TO_TICKS(1000));

		// printEEPROMData();

		if constexpr (Config::MLX::useDumpedEEPROMData) {
			MLX90640_ExtractParameters(const_cast<uint16_t*>(Config::MLX::dumpedEEPROMData), &_params);
		}
		else {
			uint16_t _ee[832] {};
			MLX90640_DumpEE(_slaveAddress, _ee);
			MLX90640_ExtractParameters(_ee, &_params);
		}

		MLX90640_SetResolution(_slaveAddress, MLX90640_RESOLUTION_16_BIT);

		setRefreshRateFromSettings();
		setModeFromSettings();

		xTaskCreatePinnedToCore(
			[](void* arg) {
				while (true)
					static_cast<MLX90640*>(arg)->tick();
			},
			"MLX",
			8 * 1024,
			this,
			20,
			nullptr,
			1
		);
	}

	void MLX90640::setRefreshRateFromSettings() {
		const auto& th = Thermaller::getInstance();

		uint8_t refreshRateValue;

		switch (th.settings.sensorSampleRate) {
			case SettingsSensorSampleRate::hz0_5:
				refreshRateValue = MLX90640_REFRESH_RATE_0_5_HZ;
				break;
			case SettingsSensorSampleRate::hz1:
				refreshRateValue = MLX90640_REFRESH_RATE_1_HZ;
				break;
			case SettingsSensorSampleRate::hz2:
				refreshRateValue = MLX90640_REFRESH_RATE_2_HZ;
				break;
			case SettingsSensorSampleRate::hz4:
				refreshRateValue = MLX90640_REFRESH_RATE_4_HZ;
				break;
			case SettingsSensorSampleRate::hz8:
				refreshRateValue = MLX90640_REFRESH_RATE_8_HZ;
				break;
			case SettingsSensorSampleRate::hz16:
				refreshRateValue = MLX90640_REFRESH_RATE_16_HZ;
				break;
			case SettingsSensorSampleRate::hz32:
				refreshRateValue = MLX90640_REFRESH_RATE_32_HZ;
				break;
			default:
				refreshRateValue = MLX90640_REFRESH_RATE_64_HZ;
				break;
		}

		MLX90640_SetRefreshRate(_slaveAddress, refreshRateValue);
	}

	void MLX90640::setModeFromSettings() {
		const auto& th = Thermaller::getInstance();

		switch (th.settings.sensorMode) {
			case SettingsSensorMode::chess:
				MLX90640_SetChessMode(_slaveAddress);
				break;

			default:
				MLX90640_SetInterleavedMode(_slaveAddress);
				break;
		}
	}

	void MLX90640::tick() {
		const auto& th = Thermaller::getInstance();

		// Fetching raw frame data
		MLX90640_GetFrameData(_slaveAddress, _frameData);

		// Computing reflected temperature. Ideally, it should be determined manually by known surroundings
		// temperature like walls, floor, etc. But for approximate estimation we could use
		// internal sensor temperature (which will be higher, ofc) and subtract ~5-12 degrees from it
		ambientTemp = MLX90640_GetTa(_frameData, &_params) - _TA_SHIFT;

		const auto reflectedTemperature =
			th.settings.reflectedTemperatureAuto
			? ambientTemp
			: th.settings.reflectedTemperatureValue;

		// Computing temperatures from raw frame data
		xSemaphoreTake(frameMutex, portMAX_DELAY);

		MLX90640_CalculateTo(
			_frameData,
			&_params,
			static_cast<float>(th.settings.emissivityPercent) / 100.f,
			reflectedTemperature,
			_rawFrame.data()
		);

		int32_t avgFrameTempSum = 0;
		size_t avgFrameTempCount = 0;

		size_t rawFrameIndex = 0;
		size_t frameIndex;
		float rawTemp;
		int16_t frameTemp;

		// Processing raw frame
		for (size_t rawFrameY = 0; rawFrameY < frameWidth; rawFrameY++) {
			for (size_t rawFrameX = 0; rawFrameX < frameHeight; rawFrameX++) {
				rawTemp = _rawFrame[rawFrameIndex];

				// Swapping X/Y, mirroring frame
				frameIndex = (frameHeight - 1 - rawFrameX) * frameWidth + (frameWidth - 1 - rawFrameY);

				// NaN values is a common problem with MLX modules - it usually means that current pixel is broken
				// We will mark such pixels as shitty ones and replace with average values later
				if (std::isnan(rawTemp)) {
					frame[frameIndex] = _frameShittyTemp;
				}
				else {
					// Converting source float temperature into integer value with factor of 10
					// So 36.6 deg Celsius will become 366 deca... Celsius? Whatever
					frameTemp = static_cast<int16_t>(rawTemp * 10.f);
					frame[frameIndex] = frameTemp;

					avgFrameTempSum += frameTemp;
					avgFrameTempCount++;
				}

				rawFrameIndex++;
			}
		}

		// Computing average temperature
		avgFrameTemp = avgFrameTempSum / avgFrameTempCount;

		// Replacing all shitty pixels with computed average value
		for (auto& i : frame)
			if (i == _frameShittyTemp)
				i = avgFrameTemp;

		xSemaphoreGive(frameMutex);

		// ESP_LOGI(_logTag, "766 = %f, 767 = %f", frame[766], frame[767]);
	}

	void MLX90640::indexToPosition(const size_t index, uint8_t& x, uint8_t& y) {
		x = index % frameWidth;
		y = index / frameWidth;
	}

	size_t MLX90640::positionToIndex(const uint8_t x, const uint8_t y) {
		return y * frameWidth + x;
	}

	void MLX90640::printEEPROMData() {
		uint16_t _ee[832] {};
		MLX90640_DumpEE(_slaveAddress, _ee);

		ESP_LOGI(_logTag, "EEPROM dump started");

		printf("\n");

		for (size_t i = 0; i < 832; ++i) {
			printf("0x%04X, ", _ee[i]);

			if ((i + 1) % 16 == 0)
				printf("\n");
		}

		printf("\n\n");

		ESP_LOGI(_logTag, "EEPROM dump finished");

		while (true) {
			vTaskDelay(pdMS_TO_TICKS(1'000));
		}
	}
}
