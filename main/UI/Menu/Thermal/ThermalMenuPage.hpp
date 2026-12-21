#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"
#include "UI/Route.hpp"
#include "Resources/Images.hpp"

namespace pizda {
	class ThermalMenuPage : public MenuPage {
		public:
			ThermalMenuPage();

			MenuRouteMenuItem environmentalItem { &Images::menuIconEnvironment, "Environment", MenuRoute::thermalEnvironmental };
			MenuRouteMenuItem measurementItem { &Images::menuIconMeasurement, "Measurement", MenuRoute::thermalMeasurement };
			MenuRouteMenuItem paletteItem { &Images::menuIconPalette, "Palette", MenuRoute::thermalPalette };
			MenuRouteMenuItem sensorItem { &Images::menuIconSensor, "Sensor", MenuRoute::thermalSensor };
			RouteMenuItem galleryItem { &Images::menuIconEnvironment, "Gallery", Route::gallery };
			CloseMenuItem closeItem {};
	};
}