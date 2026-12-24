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

	class InterfaceSettingsMenuPage : public MenuPage {
		public:
			InterfaceSettingsMenuPage();

			InterfaceTemperatureUnitMenuItem temperatureUnitItem {};
			BackMenuItem backItem {};

		private:
			static uint8_t _lastSelectedIndex;
	};
}