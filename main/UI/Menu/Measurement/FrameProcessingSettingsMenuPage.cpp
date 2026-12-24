#include "UI/Menu/Measurement/FrameProcessingSettingsMenuPage.hpp"

#include "Settings/Settings.hpp"
#include "Thermaller.hpp"

namespace pizda {
	FrameEMAMenuItem::FrameEMAMenuItem() {
		setText("Temporal filter");
		setIcon(&Images::menuIconFrameEMAFilter);
		setMin(1);
		setMax(100);
		setSmallStep(1);
		setBigStep(5);
		setValue(100 - Thermaller::getInstance().settings.frameEMAFilterPercent);
	}

	void FrameEMAMenuItem::onJoystickEvent(JoystickEvent* event) {
		IntMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.frameEMAFilterPercent = 100 - getValue();
		th.settings.writeLater();
	}

	FrameInterpolationMenuItem::FrameInterpolationMenuItem() {
		setText("Interpolation");
		setIcon(&Images::menuIconInterpolation);
		setValue(Thermaller::getInstance().settings.interpolation);
	}

	void FrameInterpolationMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::release)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.interpolation = getValue();
		th.settings.writeLater();
	}

	FrameProcessingSettingsMenuPage::FrameProcessingSettingsMenuPage() : MenuPage("Post-processing") {
		addItems({
			&frameEMAItem,
			&frameInterpolationItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t FrameProcessingSettingsMenuPage::_lastSelectedIndex = 0;
}
