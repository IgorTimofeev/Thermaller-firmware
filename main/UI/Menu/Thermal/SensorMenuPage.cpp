#include "UI/Menu/Thermal/SensorMenuPage.hpp"

#include "Settings/Settings.hpp"
#include "Thermaller.hpp"

namespace pizda {
	SampleRateMenuItem::SampleRateMenuItem() {
		setText("Sample rate");
		setIcon(&Images::menuIconSensorSampleRate);
		setVariantCount(static_cast<uint8_t>(SettingsSensorSampleRate::maxValue) + 1);
		setVariantIndex(static_cast<uint8_t>(Thermaller::getInstance().settings.sensorSampleRate));
	}

	void SampleRateMenuItem::onJoystickEvent(JoystickEvent* event) {
		VariantMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.sensorSampleRate = static_cast<SettingsSensorSampleRate>(getVariantIndex());
		th.settings.writeLater();

		th.MLX.setRefreshRateFromSettings();
	}

	const char* SampleRateMenuItem::variantToString() {
		switch (static_cast<SettingsSensorSampleRate>(getVariantIndex())) {
			case SettingsSensorSampleRate::hz0_5: return "0.5 Hz";
			case SettingsSensorSampleRate::hz1: return "1 Hz";
			case SettingsSensorSampleRate::hz2: return "2 Hz";
			case SettingsSensorSampleRate::hz4: return "4 Hz";
			case SettingsSensorSampleRate::hz8: return "8 Hz";
			case SettingsSensorSampleRate::hz16: return "16 Hz";
			case SettingsSensorSampleRate::hz32: return "32 Hz";
			default: return "64 Hz";
		}
	}

	ModeMenuItem::ModeMenuItem() {
		setText("Mode");
		setIcon(&Images::menuIconSensorMode);
		setVariantCount(static_cast<uint8_t>(SettingsSensorMode::maxValue) + 1);
		setVariantIndex(static_cast<uint8_t>(Thermaller::getInstance().settings.sensorMode));
	}

	void ModeMenuItem::onJoystickEvent(JoystickEvent* event) {
		VariantMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.sensorMode = static_cast<SettingsSensorMode>(getVariantIndex());
		th.settings.writeLater();

		th.MLX.setModeFromSettings();
	}

	const char* ModeMenuItem::variantToString() {
		switch (static_cast<SettingsSensorMode>(getVariantIndex())) {
			case SettingsSensorMode::chess: return "Chess";
			default: return "Interleaved";
		}
	}

	InterpolationMenuItem::InterpolationMenuItem() {
		setText("Interpolation");
		setIcon(&Images::menuIconInterpolation);
		setValue(Thermaller::getInstance().settings.interpolation);
	}

	void InterpolationMenuItem::onJoystickEvent(JoystickEvent* event) {
		BoolMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::release)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.interpolation = getValue();
		th.settings.writeLater();
	}

	SensorMenuPage::SensorMenuPage() : MenuPage("Sensor") {
		addItems({
			&sampleRateItem,
			&modeItem,
			&interpolationItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t SensorMenuPage::_lastSelectedIndex = 0;
}
