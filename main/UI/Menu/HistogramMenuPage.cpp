#include "UI/Menu/HistogramMenuPage.hpp"

#include "Thermaller.hpp"

namespace pizda {
	HistogramVisibleMenuItem::HistogramVisibleMenuItem() {
		setText("Visible");
		setValue(Thermaller::getInstance().settings.sensor.histogram.visible);
	}

	void HistogramVisibleMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::press)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.sensor.histogram.visible = getValue();
		th.settings.writeLater();
	}

	HistogramAutoMenuItem::HistogramAutoMenuItem() {
		setText("Auto-range");
		setValue(Thermaller::getInstance().settings.sensor.histogram.rangeAuto);
	}

	void HistogramAutoMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::press)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.sensor.histogram.rangeAuto = getValue();
		th.settings.writeLater();
	}

	HistogramMenuItem::HistogramMenuItem() {
		setMin(-40);
		setMax(300);
		setSmallStep(1);
		setBigStep(10);
	}

	MinHistogramMenuItem::MinHistogramMenuItem() {
		setText("Range min");
		setValue(Thermaller::getInstance().settings.sensor.histogram.rangeMin);
	}

	void MinHistogramMenuItem::onJoystickEvent(JoystickEvent* event) {
		IntMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.sensor.histogram.rangeMin = std::min<int32_t>(getValue(), th.settings.sensor.histogram.rangeMax - 1);
		th.settings.writeLater();
	}

	MaxHistogramMenuItem::MaxHistogramMenuItem() {
		setText("Range max");
		setValue(Thermaller::getInstance().settings.sensor.histogram.rangeMax);
	}

	void MaxHistogramMenuItem::onJoystickEvent(JoystickEvent* event) {
		IntMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.sensor.histogram.rangeMax = std::max<int32_t>(getValue(), th.settings.sensor.histogram.rangeMin + 1);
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

		setSelectedIndex(0);
	}
}
