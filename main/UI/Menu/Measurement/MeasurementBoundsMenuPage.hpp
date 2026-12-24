#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Resources/Images.hpp"
#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class MeasurementBoundsOffsetXMenuItem : public IntMenuItem {
		public:
			MeasurementBoundsOffsetXMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class MeasurementBoundsOffsetYMenuItem : public IntMenuItem {
		public:
			MeasurementBoundsOffsetYMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class MeasurementBoundsWidthMenuItem : public IntMenuItem {
		public:
			MeasurementBoundsWidthMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class MeasurementBoundsHeightMenuItem : public IntMenuItem {
		public:
			MeasurementBoundsHeightMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class MeasurementBoundsMenuPage : public MenuPage {
		public:
			MeasurementBoundsMenuPage();

			MeasurementBoundsOffsetXMenuItem offsetXItem {};
			MeasurementBoundsOffsetYMenuItem offsetYItem {};
			MeasurementBoundsWidthMenuItem horizontalItem {};
			MeasurementBoundsHeightMenuItem verticalItem {};
			BackMenuItem backItem {};

		private:
			static uint8_t _lastSelectedIndex;
	};
}