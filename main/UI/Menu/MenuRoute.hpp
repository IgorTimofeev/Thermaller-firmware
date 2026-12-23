#pragma once

#include <cstdint>
#include <array>

namespace pizda {
	enum class MenuRoute : uint8_t {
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