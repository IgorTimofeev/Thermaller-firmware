#include "UI/Menu/Measurement/MeasurementBoundsMenuPage.hpp"

#include "Thermaller.hpp"
#include "Hardware/MLX90640/MLX90640.hpp"

namespace pizda {
	MeasurementBoundsHorizontalMenuItem::MeasurementBoundsHorizontalMenuItem() {
		setText("Horizontal");
		setIcon(&Images::menuIconMeasurementRangeHorizontal);
		setMin(5);
		setMax(MLX90640::frameHeight);
		setSmallStep(1);
		setBigStep(1);
		setValue(Thermaller::getInstance().settings.measurementBounds.vertical);
	}

	void MeasurementBoundsHorizontalMenuItem::onJoystickEvent(JoystickEvent* event) {
		IntMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.measurementBounds.vertical = getValue();
		th.settings.writeLater();
	}

	MeasurementBoundsVerticalMenuItem::MeasurementBoundsVerticalMenuItem() {
		setText("Vertical");
		setIcon(&Images::menuIconMeasurementRangeVertical);
		setMin(5);
		setMax(MLX90640::frameWidth);
		setSmallStep(1);
		setBigStep(1);
		setValue(Thermaller::getInstance().settings.measurementBounds.horizontal);
	}

	void MeasurementBoundsVerticalMenuItem::onJoystickEvent(JoystickEvent* event) {
		IntMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.measurementBounds.horizontal = getValue();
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
