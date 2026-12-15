#pragma once

namespace pizda {
	enum class MenuRoute : uint8_t {
		none,
		main,

		sensor,
		emissivity,
		histogram,
		reflectedTemperature,
		environmental,

		personalization,
		palette,
		spots,
		measurement,
		measurementBounds
	};
}