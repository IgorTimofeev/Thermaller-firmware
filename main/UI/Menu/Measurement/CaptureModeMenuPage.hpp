#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"
#include "UI/Route.hpp"
#include "Resources/Images.hpp"

namespace pizda {
	class CaptureModeMenuPage : public MenuPage {
		public:
			CaptureModeMenuPage();

			RouteMenuItem galleryItem { &Images::menuIconGalleryMode, "Gallery", Route::gallery };
			MenuRouteMenuItem measurementSettingsItem { &Images::menuIconMeasurement, "Measurement", MenuRoute::measurement };
			MenuRouteMenuItem paletteItem { &Images::menuIconPalette, "Palette", MenuRoute::palette };
			MenuRouteMenuItem settingsItem { &Images::menuIconSettings, "Settings", MenuRoute::settings };
			CloseMenuItem closeItem {};

		private:
			static uint8_t _lastSelectedIndex;
	};
}