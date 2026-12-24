#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Resources/Images.hpp"
#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class OscillogramVisibleMenuItem : public BoolMenuItem {
		public:
			OscillogramVisibleMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;
	};

	class OscillogramSourceMenuItem : public VariantMenuItem {
		public:
			OscillogramSourceMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;

		protected:
			const char* variantToString() override;
	};

	class OscillogramSampleRateMenuItem : public VariantMenuItem {
		public:
			OscillogramSampleRateMenuItem();

			void onJoystickEvent(JoystickEvent* event) override;

		protected:
			const char* variantToString() override;
	};

	class OscillogramMenuPage : public MenuPage {
		public:
			OscillogramMenuPage();

			OscillogramVisibleMenuItem visibleItem {};
			OscillogramSourceMenuItem sourceItem {};
			OscillogramSampleRateMenuItem refreshRateItem {};
			BackMenuItem backItem {};

		private:
			static uint8_t _lastSelectedIndex;
	};
}