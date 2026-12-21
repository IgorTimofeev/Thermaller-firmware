#include "UI/Menu/Thermal/ReflectedTemperatureSensorMenuPage.hpp"

#include "Thermaller.hpp"

namespace pizda {
	AutoReflectedTemperatureSensorMenuItem::AutoReflectedTemperatureSensorMenuItem() {
		setText("Automatic");
		setIcon(&Images::menuIconReflectedTemperatureAuto);
		setValue(Thermaller::getInstance().settings.reflectedTemperatureAuto);
	}

	void AutoReflectedTemperatureSensorMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::release)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.reflectedTemperatureAuto = getValue();
		th.settings.writeLater();
	}

	void AutoReflectedTemperatureSensorMenuItem::onRender(Renderer* renderer, const Rectangle& bounds) {
		BoolMenuItem::onRender(renderer, bounds);

		const auto& th = Thermaller::getInstance();

		std::array<char, 7> text;
		std::snprintf(text.data(), text.size(), "%d", static_cast<int16_t>(th.MLX.ambientTemperature));

		renderRightText(renderer, bounds, rightCircleRadius + paddingRight, text.data());
	}

	ValueReflectedTemperatureSensorMenuItem::ValueReflectedTemperatureSensorMenuItem() {
		setMin(-40);
		setMax(300);
		setSmallStep(1);
		setBigStep(10);

		setText("Exact value");
		setIcon(&Images::menuIconReflectedTemperatureManual);
		setValue(Thermaller::getInstance().settings.reflectedTemperatureValue);
	}

	void ValueReflectedTemperatureSensorMenuItem::onJoystickEvent(JoystickEvent* event) {
		IntMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.reflectedTemperatureValue = getValue();
		th.settings.writeLater();
	}

	ReflectedTemperatureSensorMenuPage::ReflectedTemperatureSensorMenuPage() : MenuPage("Reflected temperature") {
		addItems({
			&autoItem,
			&valueItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t ReflectedTemperatureSensorMenuPage::_lastSelectedIndex = 0;
}
