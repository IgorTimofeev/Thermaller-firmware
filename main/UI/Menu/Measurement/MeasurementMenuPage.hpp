#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Resources/Images.hpp"
#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class EmissivityMenuItem : public IntMenuItem {
		public:
			EmissivityMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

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

			EmissivityMenuItem emissivityItem {};
			MenuRouteMenuItem reflectedTemperatureItem { &Images::menuIconReflectedTemperature, "Reflected temp", MenuRoute::reflectedTemperature };
			MenuRouteMenuItem histogramItem { &Images::menuIconHistogram, "Histogram", MenuRoute::histogram };
			MenuRouteMenuItem spotsItem { &Images::menuIconSpots, "Spots", MenuRoute::spots };
			TemperatureUnitMenuItem temperatureUnitItem {};
			MenuRouteMenuItem backItem { &Images::menuIconBack, "Back", MenuRoute::capture };

		private:
			static uint8_t _lastSelectedIndex;
	};
}