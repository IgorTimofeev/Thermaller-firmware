#include "UI/Menu/Measurement/OscillogramMenuPage.hpp"

#include "Settings/Settings.hpp"
#include "Thermaller.hpp"

namespace pizda {
	OscillogramVisibleMenuItem::OscillogramVisibleMenuItem() {
		setText("Visible");
		setIcon(&Images::menuIconEye);
		setValue(Thermaller::getInstance().settings.oscillogram.visible);
	}

	void OscillogramVisibleMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::release)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.oscillogram.visible = getValue();
		th.settings.writeLater();
	}

	OscillogramSourceMenuItem::OscillogramSourceMenuItem() {
		setText("Data source");
		setIcon(&Images::menuIconSampleRate);
		setVariantCount(static_cast<uint8_t>(SettingsOscillogramSource::maxValue) + 1);
		setVariantIndex(static_cast<uint8_t>(Thermaller::getInstance().settings.oscillogram.source));
	}

	void OscillogramSourceMenuItem::onJoystickEvent(JoystickEvent* event) {
		VariantMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.oscillogram.source = static_cast<SettingsOscillogramSource>(getVariantIndex());
		th.settings.writeLater();

		th.MLX.setRefreshRateFromSettings();
	}

	const char* OscillogramSourceMenuItem::variantToString() {
		switch (static_cast<SettingsOscillogramSource>(getVariantIndex())) {
			case SettingsOscillogramSource::min: return "Cold";
			case SettingsOscillogramSource::max: return "Hot";
			default: return "Manual";
		}
	}

	OscillogramRefreshRateMenuItem::OscillogramRefreshRateMenuItem() {
		setText("Refresh rate");
		setIcon(&Images::menuIconSampleRate);
		setVariantCount(static_cast<uint8_t>(SettingsOscillogramRefreshRate::maxValue) + 1);
		setVariantIndex(static_cast<uint8_t>(Thermaller::getInstance().settings.oscillogram.refreshRate));
	}

	void OscillogramRefreshRateMenuItem::onJoystickEvent(JoystickEvent* event) {
		VariantMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.oscillogram.refreshRate = static_cast<SettingsOscillogramRefreshRate>(getVariantIndex());
		th.settings.writeLater();

		th.MLX.setRefreshRateFromSettings();
	}

	const char* OscillogramRefreshRateMenuItem::variantToString() {
		switch (static_cast<SettingsOscillogramRefreshRate>(getVariantIndex())) {
			case SettingsOscillogramRefreshRate::hz1: return "1 Hz";
			case SettingsOscillogramRefreshRate::hz2: return "2 Hz";
			case SettingsOscillogramRefreshRate::hz4: return "4 Hz";
			case SettingsOscillogramRefreshRate::hz8: return "8 Hz";
			case SettingsOscillogramRefreshRate::hz16: return "16 Hz";
			default: return "32 Hz";
		}
	}

	OscillogramMenuPage::OscillogramMenuPage() : MenuPage("Oscillogram") {
		addItems({
			&visibleItem,
			&sourceItem,
			&refreshRateItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t OscillogramMenuPage::_lastSelectedIndex = 0;
}
