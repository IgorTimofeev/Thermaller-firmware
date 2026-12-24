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

	class SensorSettingsMenuPage : public MenuPage {
		public:
			SensorSettingsMenuPage();

			SensorSampleRateMenuItem sensorSampleRateItem {};
			SensorModeMenuItem sensorModeItem {};
			BackMenuItem backItem {};

		private:
			static uint8_t _lastSelectedIndex;
	};
}