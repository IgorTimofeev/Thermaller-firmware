#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Resources/Images.hpp"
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

	class MeasurementMenuPage : public MenuPage {
		public:
			MeasurementMenuPage();

			MenuRouteMenuItem spotsItem { &Images::menuIconSpots, "Spots", MenuRoute::spots };
			MenuRouteMenuItem boundsItem { &Images::menuIconMeasurementRange, "Bounds", MenuRoute::measurementBounds };
			TemperatureUnitMenuItem temperatureUnitItem {};
			MenuRouteMenuItem backItem { &Images::menuIconBack, "Back", MenuRoute::main };

		private:
			static uint8_t _lastSelectedIndex;
	};
}