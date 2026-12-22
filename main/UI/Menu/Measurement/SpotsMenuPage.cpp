#include "UI/Menu/Measurement/SpotsMenuPage.hpp"

#include "Thermaller.hpp"

namespace pizda {
	SpotMinMenuItem::SpotMinMenuItem() {
		setText("Cold");
		setIcon(&Images::menuIconSpotsMin);
		setValue(Thermaller::getInstance().settings.spots.min);
	}

	void SpotMinMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::release)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.spots.min = getValue();
		th.settings.writeLater();
	}

	SpotMaxMenuItem::SpotMaxMenuItem() {
		setText("Hot");
		setIcon(&Images::menuIconSpotsMax);
		setValue(Thermaller::getInstance().settings.spots.max);
	}

	void SpotMaxMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::release)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.spots.max = getValue();
		th.settings.writeLater();
	}

	SpotManualMenuItem::SpotManualMenuItem() {
		setText("Manual");
		setIcon(&Images::menuIconSpotsManual);
		setValue(Thermaller::getInstance().settings.spots.manual);
	}

	void SpotManualMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::release)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.spots.manual = getValue();
		th.settings.writeLater();
	}

	SpotsMenuPage::SpotsMenuPage() : MenuPage("Spots") {
		addItems({
			&minItem,
			&maxItem,
			&manualItem,
			&boundsItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t SpotsMenuPage::_lastSelectedIndex = 0;
}
