#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class MainMenuPage : public MenuPage {
		public:
			MainMenuPage();

			RouteMenuItem environmentalItem { "Environment", MenuRoute::environmental };
			RouteMenuItem measurementItem { "Measurement", MenuRoute::measurement };
			RouteMenuItem sensorItem { "Sensor", MenuRoute::sensor };
			RouteMenuItem personalizationItem { "Personalization", MenuRoute::personalization };
			CloseMenuItem exitItem {};
	};
}