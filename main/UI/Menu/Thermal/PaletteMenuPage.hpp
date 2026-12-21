#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Resources/Images.hpp"
#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class PaletteTypeMenuItem : public VariantMenuItem {
		public:
			PaletteTypeMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;

		protected:
			const char* variantToString() override;
	};

	class IsothermMenuItem : public IntMenuItem {
		public:
			IsothermMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class PaletteMenuPage : public MenuPage {
		public:
			PaletteMenuPage();

			PaletteTypeMenuItem paletteItem {};
			IsothermMenuItem isothermItem {};
			MenuRouteMenuItem histogramItem { &Images::menuIconHistogram, "Histogram", MenuRoute::thermalHistogram };
			MenuRouteMenuItem backItem { &Images::menuIconBack, "Back", MenuRoute::thermal };

		private:
			static uint8_t _lastSelectedIndex;
	};}