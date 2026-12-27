#include "UI/Menu/Measurement/MeasurementMenuPage.hpp"
#include "Settings/Settings.hpp"
#include "Thermaller.hpp"

namespace pizda {
	MeasurementMenuPage::MeasurementMenuPage() : MenuPage("Measurement") {
		addItems({
			&environmentItem,
			&toolsItem,
			&paletteItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t MeasurementMenuPage::_lastSelectedIndex = 0;
}
