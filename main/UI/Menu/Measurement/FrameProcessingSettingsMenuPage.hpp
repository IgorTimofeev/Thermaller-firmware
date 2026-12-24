#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Resources/Images.hpp"
#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class FrameInterpolationMenuItem : public BoolMenuItem {
		public:
			FrameInterpolationMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class FrameEMAMenuItem : public IntMenuItem {
		public:
			FrameEMAMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class FrameProcessingSettingsMenuPage : public MenuPage {
		public:
			FrameProcessingSettingsMenuPage();

			FrameEMAMenuItem frameEMAItem {};
			FrameInterpolationMenuItem frameInterpolationItem {};
			BackMenuItem backItem {};

		private:
			static uint8_t _lastSelectedIndex;
	};
}