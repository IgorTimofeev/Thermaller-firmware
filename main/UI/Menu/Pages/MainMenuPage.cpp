#include "UI/Menu/Pages/MainMenuPage.hpp"

#include "Thermaller.hpp"

namespace pizda {
	MainMenuPage::MainMenuPage() : MenuPage("Settings") {
		addItems({
			&environmentalItem,
			&measurementItem,
			&sensorItem,
			&personalizationItem,
			&exitItem
		});

		setSelectedIndex(0);
	}
}