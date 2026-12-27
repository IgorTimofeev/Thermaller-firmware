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

	class EnvironmentMenuPage : public MenuPage {
		public:
			EnvironmentMenuPage();

			EmissivityMenuItem emissivityItem {};
			MenuRouteMenuItem reflectedTemperatureItem { &Images::menuIconReflectedTemperature, "Reflected temperature", MenuRoute::reflectedTemperature };
			BackMenuItem backItem {};

		private:
			static uint8_t _lastSelectedIndex;
	};
}