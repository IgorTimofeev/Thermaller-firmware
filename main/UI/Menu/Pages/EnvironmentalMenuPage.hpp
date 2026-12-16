#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Resources/Images.hpp"
#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class EmissivityMenuItem : public IntMenuItem {
		public:
			EmissivityMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class EnvironmentalMenuPage : public MenuPage {
		public:
			EnvironmentalMenuPage();

			EmissivityMenuItem emissivityItem {};
			RouteMenuItem reflectedTemperatureItem { &Images::menuIconReflectedTemperature, "Reflected temperature", MenuRoute::reflectedTemperature };
			RouteMenuItem histogramItem { &Images::menuIconEnvironment, "Histogram", MenuRoute::histogram };
			RouteMenuItem backItem { &Images::menuIconBack, "Back", MenuRoute::main };

		private:
			static uint8_t _lastSelectedIndex;
	};
}