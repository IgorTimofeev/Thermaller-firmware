#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"
#include "Resources/Images.hpp"

namespace pizda {
	class MainMenuPage : public MenuPage {
		public:
			MainMenuPage();

			RouteMenuItem environmentalItem { &Images::menuIconEnvironment, "Environment", MenuRoute::environmental };
			RouteMenuItem measurementItem { &Images::menuIconMeasurement, "Measurement", MenuRoute::measurement };
			RouteMenuItem paletteItem { &Images::menuIconPalette, "Palette", MenuRoute::palette };
			RouteMenuItem sensorItem { &Images::menuIconSensor, "Sensor", MenuRoute::sensor };
			CloseMenuItem closeItem {};
	};
}