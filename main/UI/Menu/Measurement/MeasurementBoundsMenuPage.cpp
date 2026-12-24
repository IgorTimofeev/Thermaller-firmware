#include "UI/Menu/Measurement/MeasurementBoundsMenuPage.hpp"

#include "Thermaller.hpp"
#include "Hardware/MLX90640/MLX90640.hpp"

namespace pizda {
	MeasurementBoundsWidthMenuItem::MeasurementBoundsWidthMenuItem() {
		setText("Width");
		setIcon(&Images::menuIconMeasurementRangeWidth);
		setMin(5);
		setMax(MLX90640::frameWidth);
		setSmallStep(1);
		setBigStep(1);
		setValue(Thermaller::getInstance().settings.measurementBounds.width);
	}

	void MeasurementBoundsWidthMenuItem::onJoystickEvent(JoystickEvent* event) {
		IntMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.measurementBounds.width = getValue();
		th.settings.writeLater();
	}

	MeasurementBoundsHeightMenuItem::MeasurementBoundsHeightMenuItem() {
		setText("Height");
		setIcon(&Images::menuIconMeasurementRangeHeight);
		setMin(5);
		setMax(MLX90640::frameHeight);
		setSmallStep(1);
		setBigStep(1);
		setValue(Thermaller::getInstance().settings.measurementBounds.height);
	}

	void MeasurementBoundsHeightMenuItem::onJoystickEvent(JoystickEvent* event) {
		IntMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.measurementBounds.height = getValue();
		th.settings.writeLater();
	}

	MeasurementBoundsMenuPage::MeasurementBoundsMenuPage() : MenuPage("Measurement bounds") {
		addItems({
			&horizontalItem,
			&verticalItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t MeasurementBoundsMenuPage::_lastSelectedIndex = 0;
}
