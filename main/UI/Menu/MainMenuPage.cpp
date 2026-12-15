#include "UI/Menu/MainMenuPage.hpp"

#include "Thermaller.hpp"

namespace pizda {
	MainMenuPage::MainMenuPage() : MenuPage("Settings") {
		addItems({
			&sensorItem,
			&UIItem,
			&exitItem
		});

		setSelectedIndex(0);
	}
}
