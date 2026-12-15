#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class TemperatureUnitMenuItem : public VariantMenuItem {
		public:
			TemperatureUnitMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;

		protected:
			const char* variantToString() override;
	};

	class FPSMenuItem : public BoolMenuItem {
		public:
			FPSMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class InterpolationMenuItem : public BoolMenuItem {
		public:
			InterpolationMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class UIMenuPage : public MenuPage {
		public:
			UIMenuPage();

			RouteMenuItem paletteItem { "Palette", MenuRoute::palette };
			RouteMenuItem histogramItem { "Histogram", MenuRoute::histogram };
			RouteMenuItem spotsItem { "Spots", MenuRoute::spots };
			TemperatureUnitMenuItem temperatureUnitItem {};
			FPSMenuItem FPSItem {};
			InterpolationMenuItem interpolationItem {};

			RouteMenuItem backItem { "Back", MenuRoute::main };
	};
}