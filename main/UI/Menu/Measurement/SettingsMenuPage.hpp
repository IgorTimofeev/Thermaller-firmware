#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Resources/Images.hpp"
#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class SensorSampleRateMenuItem : public VariantMenuItem {
		public:
			SensorSampleRateMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;

		protected:
			const char* variantToString() override;
	};

	class SensorModeMenuItem : public VariantMenuItem {
		public:
			SensorModeMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;

		protected:
			const char* variantToString() override;
	};

	class InterpolationMenuItem : public BoolMenuItem {
		public:
			InterpolationMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class TemperatureUnitMenuItem : public VariantMenuItem {
		public:
			TemperatureUnitMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;

		protected:
			const char* variantToString() override;
	};

	class SettingsMenuPage : public MenuPage {
		public:
			SettingsMenuPage();

			SensorSampleRateMenuItem sensorSampleRateItem {};
			SensorModeMenuItem sensorModeItem {};
			InterpolationMenuItem frameInterpolationItem {};
			TemperatureUnitMenuItem temperatureUnitItem {};
			BackMenuItem backItem {};

		private:
			static uint8_t _lastSelectedIndex;
	};
}