#pragma once

#include <cstdint>
#include <fstream>
#include <filesystem>
#include <inttypes.h>
#include <span>

#include <esp_littlefs.h>

#include "Settings/Paths.hpp"

namespace pizda {
	namespace fs = std::filesystem;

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