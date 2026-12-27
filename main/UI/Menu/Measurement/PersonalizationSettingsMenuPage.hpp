#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Resources/Images.hpp"
#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class InterfaceTemperatureUnitMenuItem : public VariantMenuItem {
		public:
			InterfaceTemperatureUnitMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;

		protected:
			const char* variantToString() override;
	};

	class FPSIndicatorMenuItem : public BoolMenuItem {
		public:
			FPSIndicatorMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class PersonalizationSettingsMenuPage : public MenuPage {
		public:
			PersonalizationSettingsMenuPage();

			InterfaceTemperatureUnitMenuItem temperatureUnitItem {};
			FPSIndicatorMenuItem FPSIndicatorItem {};
			BackMenuItem backItem {};

		private:
			static uint8_t _lastSelectedIndex;
	};
}