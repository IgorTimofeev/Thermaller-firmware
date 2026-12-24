#include "UI/Menu/Measurement/SettingsMenuPage.hpp"

#include "Settings/Settings.hpp"
#include "Thermaller.hpp"

namespace pizda {
	SettingsMenuPage::SettingsMenuPage() : MenuPage("Settings") {
		addItems({
			&frameProcessingItem,
			&sensorItem,
			&interfaceItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t SettingsMenuPage::_lastSelectedIndex = 0;
}
