#include <cstdint>
#include <esp_timer.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <driver/gpio.h>
#include <esp_log.h>

#include <driver/i2c_master.h>

#include "Thermaller.hpp"

#include <nvs_flash.h>

#include "Config.hpp"
#include "UI/Theme.hpp"
#include "Resources/Images.hpp"
#include "Resources/Sounds.hpp"

#include "Settings/Filesystem.hpp"
#include "Settings/GalleryFilesystem.hpp"

namespace pizda {
	using namespace YOBA;

	Thermaller& Thermaller::getInstance() {
		static auto instance = Thermaller();

		return instance;
	}

	[[noreturn]] void Thermaller::start() {
		// -------------------------------- Splash screen --------------------------------

		// First, let's render a splash screen while we wait for the peripherals to finish warming up

		// Display
		displayInterface.setup(
			Config::SPI::MOSI,
			Config::SPI::SCK,
			Config::Display::SS,
			Config::Display::DC,
			Config::Display::RST,

			Config::SPI::hostDevice,
			Config::Display::SPIMode,
			Config::Display::SPIFrequencyHz
		);

		display.setup(
			&displayInterface,

			Config::Display::resolution,
			Rotation::none,
			ColorModel::RGB565
		);

		renderer.setup(
			true,
			true
		);

		renderer.setTarget(&display);

		// Rendering splash screen
		renderer.clear(&Theme::bg1);
		renderer.putImage(Rectangle(display.getSize()), &Images::splashScreen);
		renderer.flush();

		// Turning display on
		display.turnOn();

		// -------------------------------- Hardware --------------------------------

		// Settings come first
		settings.read();

		// Filesystem
		Filesystem::setup();
		GalleryFilesystem::setup();

		// I2C
		{
			i2c_master_bus_config_t bus {};
			bus.clk_source = I2C_CLK_SRC_DEFAULT;
			bus.i2c_port = Config::I2C::port;
			bus.scl_io_num = Config::I2C::SCL;
			bus.sda_io_num = Config::I2C::SDA;
			bus.glitch_ignore_cnt = 7;
			bus.flags.enable_internal_pullup = true;

			const auto state = i2c_new_master_bus(&bus, &I2CMasterBus);
			ESP_ERROR_CHECK_WITHOUT_ABORT(state);
		}

		// ADC
		{
			adc_oneshot_unit_init_cfg_t unitConfig {};
			unitConfig.unit_id = ADC_UNIT_1;
			unitConfig.clk_src = ADC_RTC_CLK_SRC_DEFAULT;
			unitConfig.ulp_mode = ADC_ULP_MODE_DISABLE;
			ESP_ERROR_CHECK(adc_oneshot_new_unit(&unitConfig, &ADCOneshotUnit1));
		}

		// Battery
		batteryVoltmeter.setup(
			Config::Battery::transistorPin,

			Config::Battery::ADCUnit,
			ADCOneshotUnit1,
			Config::Battery::ADCChannel,

			Config::Battery::dividerResistanceR1,
			Config::Battery::dividerResistanceR2
		);

		battery.setup(
			&batteryVoltmeter,
			Config::Battery::voltageMin,
			Config::Battery::voltageMax,
			8
		);

		// Audio
		audioPlayer.setup();

		// Joystick
		joystick.setup();

		// Thermal sensor
		MLX.setup(&I2CMasterBus);

		xTaskCreatePinnedToCore(
			[](void* arg) {
				while (true) {
					static_cast<MLX90640*>(arg)->tick();
				}
			},
			"MLX",
			4 * 1024,
			&MLX,
			20,
			nullptr,
			1
		);

		// -------------------------------- UI --------------------------------

		application.setRenderer(&renderer);
		application.setBackgroundColor(&Theme::bg1);

		application += &routeLayout;
		setRoute(Route::thermal);

		// -------------------------------- Main loop --------------------------------

		audioPlayer.play(&Sounds::boot);

		// This shit is blazingly 🔥 fast 🚀, so letting user enjoy logo for a few moments
		vTaskDelay(pdMS_TO_TICKS(500));

		while (true) {
			joystick.tick();
			batteryTick();

			const auto timeUs = esp_timer_get_time();

			application.tick();
			application.updateLayout();
			application.render();

			const auto newTimeUs = esp_timer_get_time();

			// FPS
			const auto newFPS = 1'000'000 / (newTimeUs - timeUs);
			FPSSum += newFPS;
			FPSCount++;

			if (newTimeUs >= FPSTimeUs) {
				FPS = FPSSum / FPSCount;

				FPSSum = 0;
				FPSCount = 0;
				FPSTimeUs = newTimeUs + FPSIntervalUs;
			}

			vTaskDelay(1);
		}
	}

	void Thermaller::setRoute(const Route route) {
		_route = route;

		routeLayout.removeAndDeleteChildren();

		switch (_route) {
			case Route::thermal: {
				page = new MLXThermalView();
				break;
			}
			case Route::gallery: {
				const auto gallery = new GalleryView();
				gallery->updateList();
				page = gallery;

				break;
			}
		}

		routeLayout += page;
	}

	void Thermaller::setMenuRoute(const MenuRoute route) {
		if (route == MenuRoute::none) {
			if (menu) {
				// Animation
				_menuAnimation.setTarget(menu);
				_menuAnimation.stop();

				_menuAnimation.setFrom({ application.getSize().getWidth(), Size::computed });
				_menuAnimation.setTo({ application.getSize().getWidth(), 0 });
				_menuAnimation.setDuration(150'000);

				_menuAnimation.setOnStateChanged([this](const AnimationState state) {
					if (state != AnimationState::completed)
						return;

					application -= menu;
					delete menu;
					menu = nullptr;
				});

				_menuAnimation.start();
			}
		}
		else {
			const auto menuDoesntExist = menu == nullptr;

			if (menuDoesntExist) {
				menu = new Menu();
				application += menu;
			}

			menu->setRoute(route);

			// Animation
			_menuAnimation.setTarget(menu);
			_menuAnimation.stop();

			_menuAnimation.setFrom({ application.getSize().getWidth(), menuDoesntExist ? static_cast<uint16_t>(0) : Size::computed });
			_menuAnimation.setTo({ application.getSize().getWidth(), Size::computed });
			_menuAnimation.setDuration(150'000);
			_menuAnimation.setOnStateChanged(nullptr);

			_menuAnimation.start();
		}
	}

	void Thermaller::batteryTick() {
		if (esp_timer_get_time() < _batteryTickTime)
			return;

		battery.tick();
		// ESP_LOGI("m", "volt: %d, charge: %f", battery.getVoltageMV(), battery.getChargeFloat());

		_batteryTickTime = esp_timer_get_time() + 1'000'000 / battery.getMultisamplingThreshold();
	}
}
