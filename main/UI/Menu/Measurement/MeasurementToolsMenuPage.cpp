#include "UI/Menu/Measurement/MeasurementToolsMenuPage.hpp"
#include "Settings/Settings.hpp"
#include "Thermaller.hpp"

namespace pizda {
	MeasurementToolsMenuPage::MeasurementToolsMenuPage() : MenuPage("Tools") {
		addItems({
			&spotsItem,
			&histogramItem,
			&oscillogramItem,
			&triggersItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t MeasurementToolsMenuPage::_lastSelectedIndex = 0;
}
