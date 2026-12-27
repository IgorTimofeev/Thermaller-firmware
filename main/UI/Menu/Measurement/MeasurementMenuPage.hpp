#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Resources/Images.hpp"
#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class MeasurementMenuPage : public MenuPage {
		public:
			MeasurementMenuPage();

			MenuRouteMenuItem environmentItem { &Images::menuIconEnvironment, "Environment", MenuRoute::measurementEnvironment };
			MenuRouteMenuItem toolsItem { &Images::menuIconMeasurementTools, "Tools", MenuRoute::measurementTools };
			MenuRouteMenuItem paletteItem { &Images::menuIconPalette, "Palette", MenuRoute::palette };
			BackMenuItem backItem {};

		private:
			static uint8_t _lastSelectedIndex;
	};
}