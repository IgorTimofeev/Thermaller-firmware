#include "UI/Menu/Measurement/TriggersMenuPage.hpp"
#include "Settings/Settings.hpp"
#include "Thermaller.hpp"
#include "Hardware/MLX90640/MLX90640.hpp"

namespace pizda {
	TriggerEnabledMenuItem::TriggerEnabledMenuItem() {
		setText("Enabled");
		setIcon(&Images::menuIconEye);
		setValue(Thermaller::getInstance().settings.triggers.enabled);
	}

	void TriggerEnabledMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::release)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.triggers.enabled = getValue();
		th.settings.writeLater();
	}

	TriggerMinMenuItem::TriggerMinMenuItem() {
		setText("Min");
		setIcon(&Images::menuIconTriggersMin);
		setMin(MLX90640::minMeasurableTemp);
		setMax(MLX90640::maxMeasurableTemp);
		setSmallStep(1);
		setBigStep(10);
		setValue(Thermaller::getInstance().settings.triggers.min);
	}

	void TriggerMinMenuItem::onJoystickEvent(JoystickEvent* event) {
		IntMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.triggers.min = getValue();
		th.settings.writeLater();
	}

	TriggerMaxMenuItem::TriggerMaxMenuItem() {
		setText("Max");
		setIcon(&Images::menuIconTriggersMax);
		setMin(MLX90640::minMeasurableTemp);
		setMax(MLX90640::maxMeasurableTemp);
		setSmallStep(1);
		setBigStep(10);
		setValue(Thermaller::getInstance().settings.triggers.max);
	}

	void TriggerMaxMenuItem::onJoystickEvent(JoystickEvent* event) {
		IntMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.triggers.max = getValue();
		th.settings.writeLater();
	}

	TriggersMenuPage::TriggersMenuPage() : MenuPage("Triggers") {
		addItems({
			&enabledItem,
			&minItem,
			&maxItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t TriggersMenuPage::_lastSelectedIndex = 0;
}
