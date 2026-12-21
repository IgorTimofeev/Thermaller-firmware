#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"
#include "UI/Route.hpp"
#include "Resources/Images.hpp"

namespace pizda {
	class GalleryMenuPage : public MenuPage {
		public:
			GalleryMenuPage();

			CallbackMenuItem deleteItem {};
			RouteMenuItem thermalItem { &Images::menuIconEnvironment, "Thermal", Route::thermal };
			CloseMenuItem closeItem {};
	};
}