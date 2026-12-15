#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class TemperatureUnitMenuItem : public VariantMenuItem {
		public:
			TemperatureUnitMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;

		protected:
			const char* variantToString() override;
	};

	class FPSMenuItem : public BoolMenuItem {
		public:
			FPSMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class PersonalizationMenuPage : public MenuPage {
		public:
			PersonalizationMenuPage();

			RouteMenuItem paletteItem { "Palette", MenuRoute::palette };
			TemperatureUnitMenuItem temperatureUnitItem {};
			FPSMenuItem FPSItem {};

			RouteMenuItem backItem { "Back", MenuRoute::main };

		private:
			static uint8_t _lastSelectedIndex;
	};
}