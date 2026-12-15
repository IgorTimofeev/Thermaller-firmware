#pragma once

#include <cstdint>

#include <NVSSettings.hpp>

#include "UI/ThermalView.hpp"

namespace pizda {
	using namespace YOBA;

	enum class SettingsSampleRate : uint8_t {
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
	
	class SettingsSensor {
		public:
			SettingsSampleRate sampleRate = SettingsSampleRate::hz32;

			bool reflectedTemperatureAuto = false;
			int16_t reflectedTemperatureValue = 0;

			uint8_t emissivityPercent = 0;

			bool interpolation = false;
			
			SettingsSensorHistogram histogram {};
	};
	
	class SettingsUISpots {
		public:
			bool min = true;
			bool max = true;
			bool manual = true;
	};
	
	class SettingsUI {
		public:
			SettingsUISpots spots {};
			ThermalPalette palette = ThermalPalette::hunting;
			SettingsTemperatureUnit temperatureUnit = SettingsTemperatureUnit::celsius;
			bool FPSCounter = false;
	};
	
	class Settings : public NVSSettings {
		public:
			SettingsSensor sensor {};
			SettingsUI UI {};

		protected:
			const char* getNamespace() override {
				return "ms";
			}

			void onRead(const NVSStream& stream) override {
				// Sensor
				sensor.sampleRate = stream.readEnum<SettingsSampleRate>(_sensorSampleRate, SettingsSampleRate::hz32);

				sensor.reflectedTemperatureAuto = stream.readBool(_sensorReflectedTemperatureAuto, true);
				sensor.reflectedTemperatureValue = stream.readInt16(_sensorReflectedTemperatureValue, 26);

				sensor.emissivityPercent = stream.readUint8(_sensorEmissivityPercent, 95);
								
				sensor.histogram.rangeAuto = stream.readBool(_sensorHistogramRangeAuto, true);
				sensor.histogram.rangeMin = stream.readInt16(_sensorHistogramRangeMin, 22);
				sensor.histogram.rangeMax = stream.readInt16(_sensorHistogramRangeMax, 37);

				sensor.interpolation = stream.readBool(_sensorInterpolation, false);
				
				// UI
				UI.spots.min = stream.readBool(_UISpotsMin, true);
				UI.spots.max = stream.readBool(_UISpotsMax, true);
				UI.spots.manual = stream.readBool(_UISpotsManual, true);

				UI.FPSCounter = stream.readBool(_UIFPSCounter, false);
				UI.temperatureUnit = stream.readEnum<SettingsTemperatureUnit>(_UITemperatureUnit, SettingsTemperatureUnit::celsius);
				UI.palette = stream.readEnum<ThermalPalette>(_UIPalette, ThermalPalette::hunting);
			}

			void onWrite(const NVSStream& stream) override {
				// Sensor
				stream.writeEnum<SettingsSampleRate>(_sensorSampleRate, sensor.sampleRate);

				stream.writeBool(_sensorReflectedTemperatureAuto, sensor.reflectedTemperatureAuto);
				stream.writeInt16(_sensorReflectedTemperatureValue, sensor.reflectedTemperatureValue);

				stream.writeUint8(_sensorEmissivityPercent, sensor.emissivityPercent);

				stream.writeBool(_sensorHistogramRangeAuto, sensor.histogram.rangeAuto);
				stream.writeInt16(_sensorHistogramRangeMin, sensor.histogram.rangeMin);
				stream.writeInt16(_sensorHistogramRangeMax, sensor.histogram.rangeMax);
				
				stream.writeBool(_sensorInterpolation, sensor.interpolation);

				// UI
				stream.writeBool(_UISpotsMin, UI.spots.min);
				stream.writeBool(_UISpotsMax, UI.spots.max);
				stream.writeBool(_UISpotsManual, UI.spots.manual);

				stream.writeBool(_UIFPSCounter, UI.FPSCounter);
				stream.writeEnum<SettingsTemperatureUnit>(_UITemperatureUnit, UI.temperatureUnit);
				stream.writeEnum<ThermalPalette>(_UIPalette, UI.palette);
			}

		private:
			constexpr static auto _sensorSampleRate = "ssr";

			constexpr static auto _sensorReflectedTemperatureAuto = "sta";
			constexpr static auto _sensorReflectedTemperatureValue = "stv";

			constexpr static auto _sensorEmissivityPercent = "sep";
			constexpr static auto _sensorTemperatureShift = "sts";
			
			constexpr static auto _sensorHistogramRangeAuto = "uha";
			constexpr static auto _sensorHistogramRangeMin = "uhi";
			constexpr static auto _sensorHistogramRangeMax = "hhx";

			constexpr static auto _sensorInterpolation = "sin";

			constexpr static auto _UISpotsMin = "usi";
			constexpr static auto _UISpotsMax = "usx";
			constexpr static auto _UISpotsManual = "usm";

			constexpr static auto _UIFPSCounter = "ufp";
			constexpr static auto _UITemperatureUnit = "utu";
			constexpr static auto _UIPalette = "upl";

	};
}
