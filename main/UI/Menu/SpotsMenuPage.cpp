#include "UI/Menu/SpotsMenuPage.hpp"

#include "Thermaller.hpp"

namespace pizda {
	SpotMinMenuItem::SpotMinMenuItem() {
		setText("Minimum");
		setValue(Thermaller::getInstance().settings.UI.spots.min);
	}

	void SpotMinMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::press)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.UI.spots.min = getValue();
		th.settings.writeLater();
	}

	SpotMaxMenuItem::SpotMaxMenuItem() {
		setText("Maximum");
		setValue(Thermaller::getInstance().settings.UI.spots.max);
	}

	void SpotMaxMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::press)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.UI.spots.max = getValue();
		th.settings.writeLater();
	}

	SpotManualMenuItem::SpotManualMenuItem() {
		setText("Manual");
		setValue(Thermaller::getInstance().settings.UI.spots.manual);
	}

	void SpotManualMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::press)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.UI.spots.manual = getValue();
		th.settings.writeLater();
	}

	SpotsMenuPage::SpotsMenuPage() : MenuPage("Spots") {
		addItems({
			&minItem,
			&maxItem,
			&manualItem,
			&backItem
		});

		setSelectedIndex(0);
	}
}
