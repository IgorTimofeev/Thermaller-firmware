#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Resources/Images.hpp"
#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class SpotBoundsWidthMenuItem : public IntMenuItem {
		public:
			SpotBoundsWidthMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class SpotBoundsHeightMenuItem : public IntMenuItem {
		public:
			SpotBoundsHeightMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class SpotBoundsMenuPage : public MenuPage {
		public:
			SpotBoundsMenuPage();

			SpotBoundsWidthMenuItem horizontalItem {};
			SpotBoundsHeightMenuItem verticalItem {};
			BackMenuItem backItem {};

		private:
			static uint8_t _lastSelectedIndex;
	};
}