#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Resources/Images.hpp"
#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class SampleRateMenuItem : public VariantMenuItem {
		public:
			SampleRateMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;

		protected:
			const char* variantToString() override;
	};

	class ModeMenuItem : public VariantMenuItem {
		public:
			ModeMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;

		protected:
			const char* variantToString() override;
	};

	class InterpolationMenuItem : public BoolMenuItem {
		public:
			InterpolationMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class SensorMenuPage : public MenuPage {
		public:
			SensorMenuPage();

			SampleRateMenuItem sampleRateItem {};
			ModeMenuItem modeItem {};
			InterpolationMenuItem interpolationItem {};
			MenuRouteMenuItem backItem { &Images::menuIconBack, "Back", MenuRoute::thermal };

		private:
			static uint8_t _lastSelectedIndex;
	};
}