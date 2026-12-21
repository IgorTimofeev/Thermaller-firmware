#pragma once

#include <cstdint>

namespace pizda {
	enum class MenuRoute : uint8_t {
		none,
		main,
		sensor,
		histogram,
		reflectedTemperature,
		environmental,
		palette,
		spots,
		measurement,
		measurementBounds
	};
}