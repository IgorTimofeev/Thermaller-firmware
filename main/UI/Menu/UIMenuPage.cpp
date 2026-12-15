#include "UI/Menu/UIMenuPage.hpp"

#include "Thermaller.hpp"

namespace pizda {
	TemperatureUnitMenuItem::TemperatureUnitMenuItem() {
		setText("Units");
		setVariantCount(static_cast<uint8_t>(SettingsTemperatureUnit::maxValue) + 1);
		setVariantIndex(static_cast<uint8_t>(Thermaller::getInstance().settings.UI.temperatureUnit));
	}

	void TemperatureUnitMenuItem::onJoystickEvent(JoystickEvent* event) {
		VariantMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.UI.temperatureUnit = static_cast<SettingsTemperatureUnit>(getVariantIndex());
		th.settings.writeLater();
	}

	const char* TemperatureUnitMenuItem::variantToString() {
		switch (static_cast<SettingsTemperatureUnit>(getVariantIndex())) {
			case SettingsTemperatureUnit::celsius: return "Celsius";
			case SettingsTemperatureUnit::fahrenheit: return "Fahrenheit";
			default: return "Kelvin";
		}
	}

	FPSMenuItem::FPSMenuItem() {
		setText("FPS");
		setValue(Thermaller::getInstance().settings.UI.FPSCounter);
	}

	void FPSMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::press)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.UI.FPSCounter = getValue();
		th.settings.writeLater();
	}

	InterpolationMenuItem::InterpolationMenuItem() {
		setText("Interpolation");
		setValue(Thermaller::getInstance().settings.sensor.interpolation);
	}

	void InterpolationMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::press)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.sensor.interpolation = getValue();
		th.settings.writeLater();
	}

	UIMenuPage::UIMenuPage() : MenuPage("Interface") {
		addItems({
			&paletteItem,
			&histogramItem,
			&spotsItem,
			&temperatureUnitItem,
			&interpolationItem,
			&FPSItem,
			&backItem
		});

		setSelectedIndex(0);
	}
}
