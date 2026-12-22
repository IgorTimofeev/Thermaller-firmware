#pragma once

#include <cstdint>
#include <fstream>
#include <span>

namespace pizda {
	class GalleryFilesystem {
		public:
			static void setup();
			static void write(const std::span<const uint8_t> data);
			static void read(const char* filename, const std::span<uint8_t> data);
			static void remove(const char* filename);

		private:
			constexpr static auto _logTag = "GalleryFS";

			static uint16_t galleryImageID;
	};
}