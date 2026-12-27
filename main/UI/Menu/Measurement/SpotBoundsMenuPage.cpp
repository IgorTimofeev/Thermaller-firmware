#include "UI/Menu/Measurement/SpotBoundsMenuPage.hpp"

#include "Thermaller.hpp"
#include "Hardware/MLX90640/MLX90640.hpp"

namespace pizda {
	SpotBoundsWidthMenuItem::SpotBoundsWidthMenuItem() {
		setText("Width");
		setIcon(&Images::menuIconSpotBoundsWidth);
		setMin(5);
		setMax(MLX90640::frameWidth);
		setSmallStep(1);
		setBigStep(1);
		setValue(Thermaller::getInstance().settings.measurementBounds.width);
	}

	void SpotBoundsWidthMenuItem::onJoystickEvent(JoystickEvent* event) {
		IntMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.measurementBounds.width = getValue();
		th.settings.writeLater();
	}

	SpotBoundsHeightMenuItem::SpotBoundsHeightMenuItem() {
		setText("Height");
		setIcon(&Images::menuIconSpotBoundsHeight);
		setMin(5);
		setMax(MLX90640::frameHeight);
		setSmallStep(1);
		setBigStep(1);
		setValue(Thermaller::getInstance().settings.measurementBounds.height);
	}

	void SpotBoundsHeightMenuItem::onJoystickEvent(JoystickEvent* event) {
		IntMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.measurementBounds.height = getValue();
		th.settings.writeLater();
	}

	SpotBoundsMenuPage::SpotBoundsMenuPage() : MenuPage("Spot bounds") {
		addItems({
			&horizontalItem,
			&verticalItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t SpotBoundsMenuPage::_lastSelectedIndex = 0;
}
