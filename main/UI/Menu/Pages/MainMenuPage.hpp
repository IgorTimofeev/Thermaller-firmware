#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"
#include "UI/Route.hpp"
#include "Resources/Images.hpp"

namespace pizda {
	class MainMenuPage : public MenuPage {
		public:
			MainMenuPage();

			RouteMenuItem galleryItem { &Images::menuIconEnvironment, "Gallery", Route::gallery };
			RouteMenuItem thermalItem { &Images::menuIconEnvironment, "Thermal", Route::thermal };

			MenuRouteMenuItem environmentalItem { &Images::menuIconEnvironment, "Environment", MenuRoute::environmental };
			MenuRouteMenuItem measurementItem { &Images::menuIconMeasurement, "Measurement", MenuRoute::measurement };
			MenuRouteMenuItem paletteItem { &Images::menuIconPalette, "Palette", MenuRoute::palette };
			MenuRouteMenuItem sensorItem { &Images::menuIconSensor, "Sensor", MenuRoute::sensor };
			CloseMenuItem closeItem {};
	};
}