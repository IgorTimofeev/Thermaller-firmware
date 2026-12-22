#include "UI/Menu/Measurement/MeasurementMenuPage.hpp"
#include "Settings/Settings.hpp"
#include "Thermaller.hpp"

namespace pizda {
	EmissivityMenuItem::EmissivityMenuItem() {
		setText("Emissivity");
		setIcon(&Images::menuIconEmissivity);
		setMin(0);
		setMax(100);
		setSmallStep(1);
		setBigStep(5);
		setValue(Thermaller::getInstance().settings.emissivityPercent);
	}

	void EmissivityMenuItem::onJoystickEvent(JoystickEvent* event) {
		IntMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.emissivityPercent = getValue();
		th.settings.writeLater();
	}

	TemperatureUnitMenuItem::TemperatureUnitMenuItem() {
		setText("Units");
		setIcon(&Images::menuIconUnits);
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
			case SettingsTemperatureUnit::celsius: return "C";
			case SettingsTemperatureUnit::fahrenheit: return "F";
			default: return "K";
		}
	}

	MeasurementMenuPage::MeasurementMenuPage() : MenuPage("Measurement") {
		addItems({
			&emissivityItem,
			&reflectedTemperatureItem,
			&spotsItem,
			&temperatureUnitItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t MeasurementMenuPage::_lastSelectedIndex = 0;
}
