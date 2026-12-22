#include "UI/Menu/Measurement/CaptureModeMenuPage.hpp"

#include "Thermaller.hpp"

namespace pizda {
	CaptureModeMenuPage::CaptureModeMenuPage() : MenuPage("Capture") {
		addItems({
			&galleryItem,
			&measurementSettingsItem,
			&paletteItem,
			&settingsItem,
			&closeItem
		});

		setSelectedIndex(0);
	}
}