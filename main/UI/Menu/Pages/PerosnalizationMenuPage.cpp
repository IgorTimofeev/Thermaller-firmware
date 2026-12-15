#include "UI/Menu/Pages/PersonalizationMenuPage.hpp"

#include "Thermaller.hpp"

namespace pizda {
	TemperatureUnitMenuItem::TemperatureUnitMenuItem() {
		setText("Units");
		setVariantCount(static_cast<uint8_t>(SettingsTemperatureUnit::maxValue) + 1);
		setVariantIndex(static_cast<uint8_t>(Thermaller::getInstance().settings.temperatureUnit));
	}

	void TemperatureUnitMenuItem::onJoystickEvent(JoystickEvent* event) {
		VariantMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.temperatureUnit = static_cast<SettingsTemperatureUnit>(getVariantIndex());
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
		setText("FPS counter");
		setValue(Thermaller::getInstance().settings.FPSCounter);
	}

	void FPSMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::press)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.FPSCounter = getValue();
		th.settings.writeLater();
	}

	PersonalizationMenuPage::PersonalizationMenuPage() : MenuPage("Personalization") {
		addItems({
			&paletteItem,
			&temperatureUnitItem,
			&FPSItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t PersonalizationMenuPage::_lastSelectedIndex = 0;
}
