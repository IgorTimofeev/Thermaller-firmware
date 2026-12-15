#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class EnvironmentalMenuPage : public MenuPage {
		public:
			EnvironmentalMenuPage();

			RouteMenuItem emissivityItem { "Emissivity", MenuRoute::emissivity };
			RouteMenuItem reflectedTemperatureItem { "Reflected temperature", MenuRoute::reflectedTemperature };
			RouteMenuItem histogramItem { "Histogram", MenuRoute::histogram };
			RouteMenuItem backItem { "Back", MenuRoute::main };

		private:
			static uint8_t _lastSelectedIndex;
	};
}