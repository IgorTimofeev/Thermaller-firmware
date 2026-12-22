#include "UI/Menu/Measurement/HistogramMenuPage.hpp"
#include "Thermaller.hpp"
#include "Hardware/MLX90640/MLX90640.hpp"

namespace pizda {
	HistogramVisibleMenuItem::HistogramVisibleMenuItem() {
		setText("Visible");
		setIcon(&Images::menuIconEye);
		setValue(Thermaller::getInstance().settings.histogram.visible);
	}

	void HistogramVisibleMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::release)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.histogram.visible = getValue();
		th.settings.writeLater();
	}

	HistogramAutoMenuItem::HistogramAutoMenuItem() {
		setText("Auto-range");
		setIcon(&Images::menuIconHistogramAutoRange);
		setValue(Thermaller::getInstance().settings.histogram.rangeAuto);
	}

	void HistogramAutoMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::release)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.histogram.rangeAuto = getValue();
		th.settings.writeLater();
	}

	HistogramMenuItem::HistogramMenuItem() {
		setMin(MLX90640::minMeasurableTemp);
		setMax(MLX90640::maxMeasurableTemp);
		setSmallStep(1);
		setBigStep(10);
	}

	MinHistogramMenuItem::MinHistogramMenuItem() {
		setText("Range min");
		setIcon(&Images::menuIconHistogramMin);
		setValue(Thermaller::getInstance().settings.histogram.rangeMin);
	}

	void MinHistogramMenuItem::onJoystickEvent(JoystickEvent* event) {
		IntMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.histogram.rangeMin = std::min<int32_t>(getValue(), th.settings.histogram.rangeMax - 1);
		th.settings.writeLater();
	}

	MaxHistogramMenuItem::MaxHistogramMenuItem() {
		setText("Range max");
		setIcon(&Images::menuIconHistogramMax);
		setValue(Thermaller::getInstance().settings.histogram.rangeMax);
	}

	void MaxHistogramMenuItem::onJoystickEvent(JoystickEvent* event) {
		IntMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.histogram.rangeMax = std::max<int32_t>(getValue(), th.settings.histogram.rangeMin + 1);
		th.settings.writeLater();
	}

	HistogramMenuPage::HistogramMenuPage() : MenuPage("Histogram") {
		addItems({
			&visibleItem,
			&autoItem,
			&minItem,
			&maxItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t HistogramMenuPage::_lastSelectedIndex = 0;
}
