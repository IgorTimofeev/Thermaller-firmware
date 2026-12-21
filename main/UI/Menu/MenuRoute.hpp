#pragma once

#include <cstdint>

namespace pizda {
	enum class MenuRoute : uint8_t {
		none,

		thermal,
		thermalSensor,
		thermalHistogram,
		thermalReflectedTemperature,
		thermalEnvironmental,
		thermalPalette,
		thermalSpots,
		thermalMeasurement,
		thermalMeasurementBounds,

		gallery
	};
}