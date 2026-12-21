#pragma once

#include <cstdint>
#include <fstream>
#include <filesystem>
#include <inttypes.h>
#include <span>

#include "esp_littlefs.h"

namespace pizda {
	class Paths {
		public:
			constexpr static auto base = "/littlefs";
			constexpr static auto gallery = "/littlefs/gallery/";
	};
}