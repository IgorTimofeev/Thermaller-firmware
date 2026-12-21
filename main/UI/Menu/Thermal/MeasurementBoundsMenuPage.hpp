#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Resources/Images.hpp"
#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class MeasurementBoundsHorizontalMenuItem : public IntMenuItem {
		public:
			MeasurementBoundsHorizontalMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class MeasurementBoundsVerticalMenuItem : public IntMenuItem {
		public:
			MeasurementBoundsVerticalMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class MeasurementBoundsMenuPage : public MenuPage {
		public:
			MeasurementBoundsMenuPage();

			MeasurementBoundsHorizontalMenuItem horizontalItem {};
			MeasurementBoundsVerticalMenuItem verticalItem {};
			MenuRouteMenuItem backItem { &Images::menuIconBack, "Back", MenuRoute::thermalMeasurement };

		private:
			static uint8_t _lastSelectedIndex;
	};
}