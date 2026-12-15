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

			RouteMenuItem sensorItem { "Sensor", MenuRoute::sensor };
			RouteMenuItem UIItem { "Interface", MenuRoute::UI };
			CloseMenuItem exitItem {};
	};
}