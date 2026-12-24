#pragma once

#include <cstdint>
#include <array>

namespace pizda {
	enum class MenuRoute : uint8_t {
		capture,

		settings,
		settingsInterface,
		settingsSensor,
		settingsFrameProcessing,

		histogram,
		reflectedTemperature,
		palette,
		spots,
		measurementBounds,
		measurement,
		oscillogram,

		gallery
	};
}