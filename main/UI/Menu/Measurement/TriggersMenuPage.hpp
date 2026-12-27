#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Resources/Images.hpp"
#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class TriggerEnabledMenuItem : public BoolMenuItem {
		public:
			TriggerEnabledMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class TriggerMinMenuItem : public IntMenuItem {
		public:
			TriggerMinMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class TriggerMaxMenuItem : public IntMenuItem {
		public:
			TriggerMaxMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class TriggersMenuPage : public MenuPage {
		public:
			TriggersMenuPage();

			TriggerEnabledMenuItem enabledItem {};
			TriggerMinMenuItem minItem {};
			TriggerMaxMenuItem maxItem {};
			BackMenuItem backItem {};

		private:
			static uint8_t _lastSelectedIndex;
	};
}