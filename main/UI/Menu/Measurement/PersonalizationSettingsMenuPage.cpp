#include "UI/Menu/Measurement/PersonalizationSettingsMenuPage.hpp"

#include "Settings/Settings.hpp"
#include "Thermaller.hpp"

namespace pizda {
	InterfaceTemperatureUnitMenuItem::InterfaceTemperatureUnitMenuItem() {
		setText("Units");
		setIcon(&Images::menuIconUnits);
		setVariantCount(static_cast<uint8_t>(SettingsTemperatureUnit::maxValue) + 1);
		setVariantIndex(static_cast<uint8_t>(Thermaller::getInstance().settings.temperatureUnit));
	}

	void InterfaceTemperatureUnitMenuItem::onJoystickEvent(JoystickEvent* event) {
		VariantMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.temperatureUnit = static_cast<SettingsTemperatureUnit>(getVariantIndex());
		th.settings.writeLater();
	}

	const char* InterfaceTemperatureUnitMenuItem::variantToString() {
		switch (static_cast<SettingsTemperatureUnit>(getVariantIndex())) {
			case SettingsTemperatureUnit::celsius: return "C";
			case SettingsTemperatureUnit::fahrenheit: return "F";
			default: return "K";
		}
	}

	FPSIndicatorMenuItem::FPSIndicatorMenuItem() {
		setText("FPS indicator");
		setIcon(&Images::menuIconFPSIndicator);
		setValue(Thermaller::getInstance().settings.FPSIndicator);
	}

	void FPSIndicatorMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::release)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.FPSIndicator = getValue();
		th.settings.writeLater();
	}

	PersonalizationSettingsMenuPage::PersonalizationSettingsMenuPage() : MenuPage("Personalization") {
		addItems({
			&temperatureUnitItem,
			&FPSIndicatorItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t PersonalizationSettingsMenuPage::_lastSelectedIndex = 0;
}
