#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Resources/Images.hpp"
#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class MeasurementToolsMenuPage : public MenuPage {
		public:
			MeasurementToolsMenuPage();

			MenuRouteMenuItem spotsItem { &Images::menuIconSpots, "Spots", MenuRoute::spots };
			MenuRouteMenuItem histogramItem { &Images::menuIconHistogram, "Histogram", MenuRoute::histogram };
			MenuRouteMenuItem oscillogramItem { &Images::menuIconOscillogram, "Oscillogram", MenuRoute::oscillogram };
			MenuRouteMenuItem triggersItem { &Images::menuIconTriggers, "Triggers", MenuRoute::triggers };
			BackMenuItem backItem {};

		private:
			static uint8_t _lastSelectedIndex;
	};
}