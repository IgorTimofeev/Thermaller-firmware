#pragma once

#include <cstdint>
#include <array>

namespace pizda {
	enum class MenuRoute : uint8_t {
		capture,

		settings,
		settingsPersonalization,
		settingsSensor,

		reflectedTemperature,
		palette,
		measurement,
		measurementEnvironment,
		measurementTools,
		spotBounds,
		histogram,
		oscillogram,
		spots,
		triggers,

		gallery
	};
}