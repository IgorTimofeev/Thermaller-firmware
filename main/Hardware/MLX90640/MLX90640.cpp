#include "Hardware/MLX90640/MLX90640.hpp"

#include <array>
#include <span>

#include <esp_log.h>
#include "Thermaller.hpp"
#include <driver/i2c_master.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include <NVSStream.hpp>
#include "Hardware/MLX90640/MLX90640API.hpp"
#include "Hardware/MLX90640/MLX90640I2CDriver.hpp"

namespace pizda {
	void MLX90640::setup(i2c_master_bus_handle_t* I2CMasterBusHandle) {
		frameMutex = xSemaphoreCreateMutex();

		// Initializing bus
		MLX90640_I2CInit(I2CMasterBusHandle, _I2CAddress, Config::MLX::I2CFrequencyHz);

		// Remarks: MLX modules are quite sensitive to power loss, which can cause random garbage to be written
		// to registers via I2C. To be honest, this is common shit for peripheral devices - when the power is
		// restored, all registers are usually being reset to their default states.
		//
		// But for SOME FUCKING REASON, the MLX factory calibration coefficients are stored in registers that
		// are NOT READ-ONLY (???). This means you can easily overwrite them and lose this invaluable data forever.
		// I personally ruined up my first MLX module this way and was absolutely pissed off by what happened.
		// 
		// So here we'll dump EEPROM data once and store it in the ESP32's EEPROM. For the paranoids, I would also
		// recommend copying this data somewhere safe and keeping it with your stash of cash.
		{
			std::array<uint16_t, _EEPROMDataSize> EEPROMData;
			std::span EEPROMDataSpan(reinterpret_cast<uint8_t*>(EEPROMData.data()), EEPROMData.size() * sizeof(uint16_t));

			// Checking if data has been dumped & written into NVS
			NVSStream stream {};
			stream.openForReading(_NVSNamespace);

			if (stream.hasKey(_NVSEEPROMDataKey)) {
				ESP_LOGI(_logTag, "Reading existing EEPROM data from NVS");
				stream.readBlob(_NVSEEPROMDataKey, EEPROMDataSpan);
			}
			else {
				// Reopening stream for writing
				stream.close();
				stream.openForWriting(_NVSNamespace);

				// Dumping data
				ESP_LOGI(_logTag, "Dumping EEPROM data");
				MLX90640_DumpEE(_I2CAddress, EEPROMData.data());

				// Writing data
				ESP_LOGI(_logTag, "Writing EEPROM data into NVS");
				stream.writeBlob(_NVSEEPROMDataKey, EEPROMDataSpan);

				stream.commit();
			}

			stream.close();

			// Extracting parameters
			MLX90640_ExtractParameters(EEPROMData.data(), &_params);
		}

		// 16 bits are good enough
		MLX90640_SetResolution(_I2CAddress, MLX90640_RESOLUTION_16_BIT);

		// Updating stuff from settings
		setRefreshRateFromSettings();
		setModeFromSettings();

		// Using 2nd core for frame fetching & computing shit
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

		MLX90640_SetRefreshRate(_I2CAddress, refreshRateValue);
	}

	void MLX90640::setModeFromSettings() {
		const auto& th = Thermaller::getInstance();

		switch (th.settings.sensorMode) {
			case SettingsSensorMode::chess:
				MLX90640_SetChessMode(_I2CAddress);
				break;

			default:
				MLX90640_SetInterleavedMode(_I2CAddress);
				break;
		}
	}

	void MLX90640::tick() {
		const auto& th = Thermaller::getInstance();

		// Fetching raw frame data
		MLX90640_GetFrameData(_I2CAddress, _frameData);

		// Computing reflected temperature. Ideally, it should be determined manually by known surroundings
		// temperature like walls, floor, etc. But for approximate estimation we could use
		// internal sensor temperature (which will be higher, ofc) and subtract ~5-12 degrees from it
		ambientTemp = MLX90640_GetTa(_frameData, &_params) - _ambientTempShift;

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
		int32_t frameTemp;

		const auto EMAFilterPercentOld = static_cast<int32_t>(100 - th.settings.frameEMAFilterPercent);
		const auto EMAFilterPercentNew = static_cast<int32_t>(th.settings.frameEMAFilterPercent);

		// Processing raw frame
		for (size_t rawFrameY = 0; rawFrameY < frameWidth; rawFrameY++) {
			for (size_t rawFrameX = 0; rawFrameX < frameHeight; rawFrameX++) {
				rawTemp = _rawFrame[rawFrameIndex];

				// Swapping X/Y, mirroring frame
				frameIndex = (frameHeight - 1 - rawFrameX) * frameWidth + (frameWidth - 1 - rawFrameY);

				// NaN values is a common problem with MLX modules - it usually means that current pixel is broken
				// We will mark such pixels as shitty ones and replace with average values later
				if (std::isnan(rawTemp)) {
					frame[frameIndex] = _shittyTemp;
				}
				else {
					// Applying EMA filter to smooth out output
					frameTemp =
						static_cast<int32_t>(frame[frameIndex]) * EMAFilterPercentOld / 100
						// Also converting source float temperature into integer value with factor of 10
						// So 36.6 deg Celsius will become 366 deca... Celsius? Whatever
						+ static_cast<int32_t>(rawTemp * 10.f) * EMAFilterPercentNew / 100;

					frame[frameIndex] = static_cast<int16_t>(frameTemp);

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
			if (i == _shittyTemp)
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
		MLX90640_DumpEE(_I2CAddress, _ee);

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
