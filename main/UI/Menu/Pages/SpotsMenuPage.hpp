#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class SpotMinMenuItem : public BoolMenuItem {
		public:
			SpotMinMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class SpotMaxMenuItem : public BoolMenuItem {
		public:
			SpotMaxMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class SpotManualMenuItem : public BoolMenuItem {
		public:
			SpotManualMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class SpotsMenuPage : public MenuPage {
		public:
			SpotsMenuPage();

			SpotMinMenuItem minItem {};
			SpotMaxMenuItem maxItem {};
			SpotManualMenuItem manualItem {};
			RouteMenuItem backItem { "Back", MenuRoute::main };

		private:
			static uint8_t _lastSelectedIndex;
	};
}