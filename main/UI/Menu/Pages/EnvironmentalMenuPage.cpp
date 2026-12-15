#include "UI/Menu/Pages/EnvironmentalMenuPage.hpp"
#include "Settings/Settings.hpp"
#include "Thermaller.hpp"

namespace pizda {
	EnvironmentalMenuPage::EnvironmentalMenuPage() : MenuPage("Environment") {
		addItems({
			&emissivityItem,
			&reflectedTemperatureItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t EnvironmentalMenuPage::_lastSelectedIndex = 0;
}
