#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Resources/Images.hpp"
#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class SettingsMenuPage : public MenuPage {
		public:
			SettingsMenuPage();

			MenuRouteMenuItem frameProcessingItem { &Images::menuIconFrameProcessingSettings, "Post-processing", MenuRoute::settingsFrameProcessing };
			MenuRouteMenuItem sensorItem { &Images::menuIconSensorSettings, "Sensor", MenuRoute::settingsSensor };
			MenuRouteMenuItem interfaceItem { &Images::menuIconInterfaceSettings, "Interface", MenuRoute::settingsInterface };
			BackMenuItem backItem {};

		private:
			static uint8_t _lastSelectedIndex;
	};
}