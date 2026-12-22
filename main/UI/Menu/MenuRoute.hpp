#pragma once

#include <cstdint>

namespace pizda {
	enum class MenuRoute : uint8_t {
		none,

		capture,

		settings,
		histogram,
		reflectedTemperature,
		palette,
		spots,
		measurementBounds,
		measurement,

		gallery
	};
}