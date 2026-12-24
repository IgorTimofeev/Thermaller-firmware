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

	OscillogramSampleRateMenuItem::OscillogramSampleRateMenuItem() {
		setText("Sample rate");
		setIcon(&Images::menuIconSampleRate);
		setVariantCount(static_cast<uint8_t>(SettingsOscillogramSampleRate::maxValue) + 1);
		setVariantIndex(static_cast<uint8_t>(Thermaller::getInstance().settings.oscillogram.sampleRate));
	}

	void OscillogramSampleRateMenuItem::onJoystickEvent(JoystickEvent* event) {
		VariantMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.oscillogram.sampleRate = static_cast<SettingsOscillogramSampleRate>(getVariantIndex());
		th.settings.writeLater();

		th.MLX.setRefreshRateFromSettings();
	}

	const char* OscillogramSampleRateMenuItem::variantToString() {
		switch (static_cast<SettingsOscillogramSampleRate>(getVariantIndex())) {
			case SettingsOscillogramSampleRate::hz0_25: return "1/4 Hz";
			case SettingsOscillogramSampleRate::hz0_5: return "1/2 Hz";
			case SettingsOscillogramSampleRate::hz1: return "1 Hz";
			case SettingsOscillogramSampleRate::hz2: return "2 Hz";
			case SettingsOscillogramSampleRate::hz4: return "4 Hz";
			case SettingsOscillogramSampleRate::hz8: return "8 Hz";
			case SettingsOscillogramSampleRate::hz16: return "16 Hz";
			case SettingsOscillogramSampleRate::hz32: return "32 Hz";
			default: return "64 Hz";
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
