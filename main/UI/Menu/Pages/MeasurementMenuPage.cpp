#include "UI/Menu/Pages/MeasurementMenuPage.hpp"
#include "Settings/Settings.hpp"
#include "Thermaller.hpp"

namespace pizda {
	MeasurementMenuPage::MeasurementMenuPage() : MenuPage("Measurement") {
		addItems({
			&spotsItem,
			&boundsItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t MeasurementMenuPage::_lastSelectedIndex = 0;
}
