#pragma once

#include <esp_log.h>
#include <esp_adc/adc_oneshot.h>
#include <array>
#include <optional>

#include <YOBA/Core.hpp>
#include <YOBA/Rendering.hpp>
#include <YOBA/UI.hpp>
#include <YOBA/Hardware.hpp>

#include <AudioPlayer.hpp>
#include <Buzzer.hpp>
#include <ADCVoltmeter.hpp>

#include "Config.hpp"
#include "UI/Menu/MenuRoute.hpp"
#include "UI/ThermalView.hpp"
#include "UI/GalleryView.hpp"
#include "UI/Menu/Menu.hpp"
#include "UI/Route.hpp"
#include "UI/Router.hpp"
#include "Hardware/MLX90640/MLX90640.hpp"
#include "Hardware/Joystick/Joystick.hpp"
#include "Settings/Settings.hpp"

namespace pizda {
	using namespace YOBA;

	class Thermaller {
		public:
			static Thermaller& getInstance();

			[[noreturn]] void start();

			// -------------------------------- Hardware --------------------------------

			SPIDisplayInterface displayInterface {};
			ST7789Display display {};
			RGB565BufferedRenderer renderer {};

			// Thermal sensor
			MLX90640 MLX {};

			// Battery
			TransistorControlledADCVoltmeter batteryVoltmeter {};
			ADCBattery battery {};

			// Audio
			Buzzer buzzer {
				Config::buzzer::gpio,
				Config::buzzer::channel
			};

			AudioPlayer audioPlayer { &buzzer };

			// Joystick
			Joystick joystick {};

			// -------------------------------- UI --------------------------------

			Application application {};
			Layout routeLayout {};
			Element* page = nullptr;
			Menu* menu = nullptr;
			Router<MenuRoute, 8> menuRouter {};

			constexpr static uint32_t FPSIntervalUs = 500'000;
			int64_t FPSTimeUs = 0;
			uint32_t FPSSum = 0;
			size_t FPSCount = 0;
			uint8_t FPS = 0;

			void setRoute(const Route route);
			void fromMenuRoute();

			// -------------------------------- Other shit --------------------------------

			i2c_master_bus_handle_t I2CMasterBus {};
			adc_oneshot_unit_handle_t ADCOneshotUnit1 {};

			Settings settings;

		private:
			constexpr static auto _logTag = "Thermaller";

			Thermaller() = default;

			Route _route = Route::capture;
			SizeAnimation _menuAnimation {};

			int64_t _batteryTickTime = 0;
			void batteryTick();
	};
}