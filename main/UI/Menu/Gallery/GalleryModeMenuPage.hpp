#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"
#include "UI/Route.hpp"
#include "Resources/Images.hpp"

namespace pizda {
	class GalleryModeMenuPage : public MenuPage {
		public:
			GalleryModeMenuPage();

			CallbackMenuItem deleteItem {};
			MenuRouteMenuItem paletteItem { &Images::menuIconPalette, "Palette", MenuRoute::palette };
			RouteMenuItem captureModeItem { &Images::menuIconCaptureMode, "Capture", Route::capture };
			CloseMenuItem closeItem {};

		private:
			static uint8_t _lastSelectedIndex;
	};
}