#include "UI/Menu/Thermal/ThermalMenuPage.hpp"

#include "Thermaller.hpp"

namespace pizda {
	ThermalMenuPage::ThermalMenuPage() : MenuPage("Thermal") {
		addItems({
			&environmentalItem,
			&paletteItem,
			&measurementItem,
			&sensorItem,
			&galleryItem,
			&closeItem
		});

		setSelectedIndex(0);
	}
}