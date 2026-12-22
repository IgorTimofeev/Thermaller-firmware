#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Resources/Images.hpp"
#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class HistogramVisibleMenuItem : public BoolMenuItem {
		public:
			HistogramVisibleMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class HistogramAutoMenuItem : public BoolMenuItem {
		public:
			HistogramAutoMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class HistogramMenuItem : public IntMenuItem {
		public:
			HistogramMenuItem();
	};

	class MinHistogramMenuItem : public HistogramMenuItem {
		public:
			MinHistogramMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class MaxHistogramMenuItem : public HistogramMenuItem {
		public:
			MaxHistogramMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class HistogramMenuPage : public MenuPage {
		public:
			HistogramMenuPage();

			HistogramVisibleMenuItem visibleItem {};
			HistogramAutoMenuItem autoItem {};
			MinHistogramMenuItem minItem {};
			MaxHistogramMenuItem maxItem {};
			MenuRouteMenuItem backItem { &Images::menuIconBack, "Back", MenuRoute::capture };

		private:
			static uint8_t _lastSelectedIndex;
	};
}