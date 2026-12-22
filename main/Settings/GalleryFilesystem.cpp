#include "Settings/GalleryFilesystem.hpp"

#include <filesystem>
#include <inttypes.h>

#include <esp_log.h>

#include "Settings/Paths.hpp"
#include "Settings/Filesystem.hpp"

namespace pizda {
	void GalleryFilesystem::setup() {
		std::error_code ec;
		galleryImageID = 0;

		// Iterating over images
		for (const auto& entry : fs::directory_iterator(Paths::gallery, ec)) {
			if (!entry.is_regular_file(ec))
				continue;

			// Name without extension
			const auto filename = entry.path().stem().string();

			// Processing only sexy images
			if (filename.starts_with("img_")) {
				// Computing max image ID
				uint16_t id = 0;
				std::from_chars(filename.data() + 4, filename.data() + filename.size(), id);

				if (id > galleryImageID)
					galleryImageID = id;
			}
			// Deleting trash
			else {
				ESP_LOGW(_logTag, "Removing trash: %s", filename.data());
				fs::remove(entry);
			}
		}
	}

	void GalleryFilesystem::write(const std::span<const uint8_t> data) {
		galleryImageID++;

		std::array<char, 32> path;

		std::snprintf(
			path.data(),
			path.size(),
			"%simg_%05" PRIu16 ".thm",
			Paths::gallery,
			galleryImageID
		);

		const auto file = std::fopen(path.data(), "wb");

		if (!file) {
			ESP_LOGE(_logTag, "Failed to open file %s", path.data());
			return;
		}

		std::fwrite(data.data(), sizeof(uint8_t), data.size(), file);
		std::fclose(file);
	}

	void GalleryFilesystem::read(const char* filename, const std::span<uint8_t> data) {
		std::array<char, 32> path;

		std::snprintf(
			path.data(),
			path.size(),
			"%s%s",
			Paths::gallery,
			filename
		);

		const auto file = std::fopen(path.data(), "rb");

		if (!file) {
			ESP_LOGE(_logTag, "Failed to open file %s", path.data());
			return;
		}

		std::fread(data.data(), sizeof(uint8_t), data.size(), file);
		std::fclose(file);
	}

	void GalleryFilesystem::remove(const char* filename) {
		std::array<char, 32> path;

		std::snprintf(
			path.data(),
			path.size(),
			"%s%s",
			Paths::gallery,
			filename
		);

		fs::remove(path.data());
	}

	uint16_t GalleryFilesystem::galleryImageID = 0;
}
