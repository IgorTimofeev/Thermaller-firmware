#pragma once

#include <cstdint>

#include <NVSSettings.hpp>

#include "Hardware/MLX90640/MLX90640.hpp"

namespace pizda {
	using namespace YOBA;

	enum class ThermalPalette : uint8_t {
		hunting,
		ironbow,
		arctic,
		whiteHot,
		blackHot,

		maxValue = blackHot
	};

	enum class SettingsSensorSampleRate : uint8_t {
		hz0_5,
		hz1,
		hz2,
		hz4,
		hz8,
		hz16,
		hz32,
		hz64,

		maxValue = hz64
	};

	enum class SettingsSensorMode : uint8_t {
		chess,
		interleaved,

		maxValue = interleaved
	};

	enum class SettingsTemperatureUnit : uint8_t {
		celsius,
		fahrenheit,
		kelvin,

		maxValue = kelvin
	};
	
	class SettingsSensorHistogram {
		public:
			bool visible = true;
			bool rangeAuto = true;
			int16_t rangeMin = 0;
			int16_t rangeMax = 0;
	};

	enum class SettingsOscillogramSampleRate : uint8_t {
		hz0_25,
		hz0_5,
		hz1,
		hz2,
		hz4,
		hz8,
		hz16,
		hz32,
		hz64,

		maxValue = hz64
	};

	enum class SettingsOscillogramSource : uint8_t {
		min,
		max,
		manual,

		maxValue = manual
	};

	class SettingsSensorOscillogram {
		public:
			bool visible = true;
			SettingsOscillogramSource source = SettingsOscillogramSource::manual;
			SettingsOscillogramSampleRate sampleRate = SettingsOscillogramSampleRate::hz1;
	};
	
	class SettingsUISpots {
		public:
			bool min = true;
			bool max = true;
			bool manual = true;
	};

	class SettingsUIMeasurementBounds {
		public:
			uint8_t width = 0;
			uint8_t height = 0;
	};

	class SettingsTriggers {
		public:
			bool enabled = true;
			int16_t min = 0;
			int16_t max = 0;
	};
	
	class Settings : public NVSSettings {
		public:
			SettingsSensorSampleRate sensorSampleRate = SettingsSensorSampleRate::hz32;
			SettingsSensorMode sensorMode = SettingsSensorMode::chess;

			bool reflectedTemperatureAuto = false;
			int16_t reflectedTemperatureValue = 0;

			uint8_t emissivityPercent = 0;
			uint8_t frameEMAFilterPercent = 0;

			SettingsSensorHistogram histogram {};
			SettingsSensorOscillogram oscillogram {};

			bool interpolation = false;
			bool FPSIndicator = false;

			SettingsUISpots spots {};
			ThermalPalette palette = ThermalPalette::hunting;
			int16_t isotherm = 0;
			SettingsUIMeasurementBounds measurementBounds {};
			SettingsTemperatureUnit temperatureUnit = SettingsTemperatureUnit::celsius;
			SettingsTriggers triggers {};

		protected:
			const char* getNamespace() override {
				return "ms";
			}

			void onRead(const NVSStream& stream) override {
				// Sensor
				sensorSampleRate = stream.readEnum<SettingsSensorSampleRate>(_sensorSampleRate, SettingsSensorSampleRate::hz32);
				sensorMode = stream.readEnum<SettingsSensorMode>(_sensorMode, SettingsSensorMode::chess);

				reflectedTemperatureAuto = stream.readBool(_reflectedTemperatureAuto, true);
				reflectedTemperatureValue = stream.readInt16(_reflectedTemperatureValue, 26);

				emissivityPercent = stream.readUint8(_emissivityPercent, 95);
				frameEMAFilterPercent = stream.readUint8(_frameEMAFilterPercent, 90);

				histogram.visible = stream.readBool(_histogramVisible, true);
				histogram.rangeAuto = stream.readBool(_histogramRangeAuto, true);
				histogram.rangeMin = stream.readInt16(_histogramRangeMin, 22);
				histogram.rangeMax = stream.readInt16(_histogramRangeMax, 37);

				oscillogram.visible = stream.readBool(_oscillogramVisible, false);
				oscillogram.source = stream.readEnum<SettingsOscillogramSource>(_oscillogramSource, SettingsOscillogramSource::manual);
				oscillogram.sampleRate = stream.readEnum<SettingsOscillogramSampleRate>(_oscillogramSampleRate, SettingsOscillogramSampleRate::hz1);

				triggers.enabled = stream.readBool(_triggersEnabled, false);
				triggers.min = stream.readInt16(_triggersMin, -10);
				triggers.max = stream.readInt16(_triggersMax, 40);

				interpolation = stream.readBool(_interpolation, false);
				FPSIndicator = stream.readBool(_FPSIndicator, false);

				// UI
				spots.min = stream.readBool(_spotsMin, true);
				spots.max = stream.readBool(_spotsMax, true);
				spots.manual = stream.readBool(_spotsManual, true);

				measurementBounds.width = stream.readUint8(_measurementBoundsHorizontal, static_cast<uint32_t>(MLX90640::frameWidth) * 6 / 10);
				measurementBounds.height = stream.readUint8(_measurementBoundsVertical, static_cast<uint32_t>(MLX90640::frameHeight) * 5 / 10);

				temperatureUnit = stream.readEnum<SettingsTemperatureUnit>(_temperatureUnit, SettingsTemperatureUnit::celsius);
				palette = stream.readEnum<ThermalPalette>(_palette, ThermalPalette::hunting);
				isotherm = stream.readInt16(_isotherm, MLX90640::maxMeasurableTemp);
			}

			void onWrite(const NVSStream& stream) override {
				// Sensor
				stream.writeEnum<SettingsSensorSampleRate>(_sensorSampleRate, sensorSampleRate);
				stream.writeEnum<SettingsSensorMode>(_sensorMode, sensorMode);

				stream.writeBool(_reflectedTemperatureAuto, reflectedTemperatureAuto);
				stream.writeInt16(_reflectedTemperatureValue, reflectedTemperatureValue);

				stream.writeUint8(_emissivityPercent, emissivityPercent);
				stream.writeUint8(_frameEMAFilterPercent, frameEMAFilterPercent);

				stream.writeBool(_histogramVisible, histogram.visible);
				stream.writeBool(_histogramRangeAuto, histogram.rangeAuto);
				stream.writeInt16(_histogramRangeMin, histogram.rangeMin);
				stream.writeInt16(_histogramRangeMax, histogram.rangeMax);

				stream.writeBool(_oscillogramVisible, oscillogram.visible);
				stream.writeEnum<SettingsOscillogramSource>(_oscillogramSource, oscillogram.source);
				stream.writeEnum<SettingsOscillogramSampleRate>(_oscillogramSampleRate, oscillogram.sampleRate);

				stream.writeBool(_triggersEnabled, triggers.enabled);
				stream.writeInt16(_triggersMin, triggers.min);
				stream.writeInt16(_triggersMax, triggers.max);

				stream.writeBool(_interpolation, interpolation);
				stream.writeBool(_FPSIndicator, FPSIndicator);

				// UI
				stream.writeBool(_spotsMin, spots.min);
				stream.writeBool(_spotsMax, spots.max);
				stream.writeBool(_spotsManual, spots.manual);

				stream.writeUint8(_measurementBoundsHorizontal, measurementBounds.width);
				stream.writeUint8(_measurementBoundsVertical, measurementBounds.height);

				stream.writeEnum<SettingsTemperatureUnit>(_temperatureUnit, temperatureUnit);
				stream.writeEnum<ThermalPalette>(_palette, palette);
				stream.writeInt16(_isotherm, isotherm);
			}

		private:
			constexpr static auto _sensorSampleRate = "ssr";
			constexpr static auto _sensorMode = "smd";

			constexpr static auto _reflectedTemperatureAuto = "rta";
			constexpr static auto _reflectedTemperatureValue = "rtv";

			constexpr static auto _emissivityPercent = "emp";
			constexpr static auto _frameEMAFilterPercent = "fep";

			constexpr static auto _histogramVisible = "hvs";
			constexpr static auto _histogramRangeAuto = "hra";
			constexpr static auto _histogramRangeMin = "hri";
			constexpr static auto _histogramRangeMax = "hrx";

			constexpr static auto _oscillogramVisible = "ovs";
			constexpr static auto _oscillogramSource = "osc";
			constexpr static auto _oscillogramSampleRate = "osr";

			constexpr static auto _interpolation = "int";
			constexpr static auto _FPSIndicator = "fps";

			constexpr static auto _triggersEnabled = "tre";
			constexpr static auto _triggersMin = "tri";
			constexpr static auto _triggersMax = "trx";

			constexpr static auto _spotsMin = "spi";
			constexpr static auto _spotsMax = "spx";
			constexpr static auto _spotsManual = "spm";

			constexpr static auto _measurementBoundsHorizontal = "mbw";
			constexpr static auto _measurementBoundsVertical = "mbh";

			constexpr static auto _temperatureUnit = "tmu";
			constexpr static auto _palette = "plt";
			constexpr static auto _isotherm = "ist";

	};
}
