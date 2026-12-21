#include "UI/Menu/Pages/MainMenuPage.hpp"

#include "Thermaller.hpp"

namespace pizda {
	MainMenuPage::MainMenuPage() : MenuPage("Settings") {
		addItems({
			&galleryItem,
			&thermalItem,
			&environmentalItem,
			&paletteItem,
			&measurementItem,
			&sensorItem,
			&closeItem
		});

		setSelectedIndex(0);
	}
}