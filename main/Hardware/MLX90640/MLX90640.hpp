#pragma once

#include <array>
#include <limits>

#include <esp_log.h>
#include <driver/i2c_master.h>

#include "Hardware/MLX90640/MLX90640API.hpp"
#include "Hardware/MLX90640/MLX90640I2CDriver.hpp"

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include <YOBA/Core.hpp>

namespace pizda {
	using namespace YOBA;

    class MLX90640 {
	    public:
	        MLX90640() = default;

	        constexpr static uint8_t frameWidth = 32;
	        constexpr static uint8_t frameHeight = 24;

	        constexpr static int16_t minMeasurableTemp = -40;
	        constexpr static int16_t maxMeasurableTemp = 300;

    		float ambientTemp = 0;

    		SemaphoreHandle_t frameMutex = nullptr;
    		std::array<int16_t, frameWidth * frameHeight> frame {};
    		int16_t avgFrameTemp = 0;

	        void setup(i2c_master_bus_handle_t* I2CMasterBusHandle);
	        void setRefreshRateFromSettings();
	        void setModeFromSettings();
	        void tick();

			static void indexToPosition(const size_t index, uint8_t& x, uint8_t& y);
    		static size_t positionToIndex(const uint8_t x, const uint8_t y);

        private:
    		constexpr static auto _logTag = "MLX";
	        constexpr static uint8_t _slaveAddress = 0x33;
    		constexpr static uint8_t _TA_SHIFT = 8;
			constexpr static int16_t _frameShittyTemp = std::numeric_limits<int16_t>::min();

	        paramsMLX90640 _params {};
	        uint16_t _frameData[834] {};
	    	std::array<float, frameWidth * frameHeight> _rawFrame {};

    		void printEEPROMData();
    };
}
