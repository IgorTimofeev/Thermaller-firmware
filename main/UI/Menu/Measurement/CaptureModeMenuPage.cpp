#include "UI/Menu/Measurement/CaptureModeMenuPage.hpp"

#include "Thermaller.hpp"

namespace pizda {
	CaptureModeMenuPage::CaptureModeMenuPage() : MenuPage("Capture") {
		addItems({
			&measurementSettingsItem,
			&galleryItem,
			&settingsItem,
			&closeItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t CaptureModeMenuPage::_lastSelectedIndex = 0;
}