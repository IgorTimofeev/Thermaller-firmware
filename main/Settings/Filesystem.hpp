#pragma once

#include <cstdint>
#include <fstream>
#include <filesystem>
#include <inttypes.h>
#include <span>

#include "esp_littlefs.h"

namespace pizda {
	namespace fs = std::filesystem;

	class Paths {
		public:
			constexpr static auto base = "/littlefs";
			constexpr static auto gallery = "/littlefs/gallery/";
	};

	class Filesystem {
		public:
			static void setup() {
				esp_vfs_littlefs_conf_t conf {};
				conf.base_path = Paths::base;
				conf.partition_label = "storage";
				conf.format_if_mount_failed = true;
				conf.dont_mount = false;

			    const auto err = esp_vfs_littlefs_register(&conf);

			    if (err != ESP_OK) {
			        if (err == ESP_FAIL) {
			            ESP_LOGE(_logTag, "Failed to mount or format filesystem");
			        }
			    	else if (err == ESP_ERR_NOT_FOUND) {
			            ESP_LOGE(_logTag, "Failed to find LittleFS partition");
			        }
			    	else {
			            ESP_LOGE(_logTag, "Failed to initialize LittleFS (%s)", esp_err_to_name(err));
			        }

			        return;
			    }

				createDirectories(Paths::gallery);
			}

			static void writeNextFile(const std::span<const uint8_t> data) {
				static uint32_t counter = 0;
				counter++;

				std::array<char, 32> pathBuffer {};
				std::snprintf(pathBuffer.data(), pathBuffer.size(), "%s%" PRIu32 ".thm", Paths::gallery, counter);

				const auto file = std::fopen(pathBuffer.data(), "wb");

				if (!file) {
					ESP_LOGE(_logTag, "Failed to open file %s", pathBuffer.data());
					return;
				}

				std::fwrite(data.data(), sizeof(uint8_t), data.size(), file);
				std::fclose(file);
			}

			static void readFile(const char* path, const std::span<uint8_t> data) {
				const auto file = std::fopen(path, "rb");

				if (!file) {
					ESP_LOGE(_logTag, "Failed to open file %s", path);
					return;
				}

				std::fread(data.data(), sizeof(uint8_t), data.size(), file);
				std::fclose(file);
			}

		private:
			constexpr static auto _logTag = "FS";

			static void createDirectories(const char* path) {
				std::error_code ec;
				fs::create_directories(path, ec);

				if (ec)
					ESP_LOGE(_logTag, "Failed to create directory %s", path);
			}
	};
}