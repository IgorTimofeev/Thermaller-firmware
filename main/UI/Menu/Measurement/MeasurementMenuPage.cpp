#include "UI/Menu/Measurement/MeasurementMenuPage.hpp"
#include "Settings/Settings.hpp"
#include "Thermaller.hpp"

namespace pizda {
	EmissivityMenuItem::EmissivityMenuItem() {
		setText("Emissivity");
		setIcon(&Images::menuIconEmissivity);
		setMin(0);
		setMax(100);
		setSmallStep(1);
		setBigStep(5);
		setValue(Thermaller::getInstance().settings.emissivityPercent);
	}

	void EmissivityMenuItem::onJoystickEvent(JoystickEvent* event) {
		IntMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.emissivityPercent = getValue();
		th.settings.writeLater();
	}

	MeasurementMenuPage::MeasurementMenuPage() : MenuPage("Measurement") {
		addItems({
			&emissivityItem,
			&reflectedTemperatureItem,
			&spotsItem,
			&histogramItem,
			&oscillogramItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t MeasurementMenuPage::_lastSelectedIndex = 0;
}
