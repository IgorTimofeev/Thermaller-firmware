#pragma once

#include <span>
#include <cstdint>
#include <fstream>
#include <filesystem>
#include <vector>

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Config.hpp"
#include "Config.hpp"
#include "Config.hpp"
#include "Config.hpp"
#include "Theme.hpp"
#include "ThermalView.hpp"
#include "Hardware/MLX90640/MLX90640.hpp"
#include "Settings/Filesystem.hpp"

namespace pizda {
	using namespace YOBA;

	class GalleryView;

	class GalleryItemView : public SelectorItem {
		public:
			GalleryItemView(GalleryView* galleryView);

			void load(size_t fileIndexVal);

			std::array<int16_t, MLX90640::frameWidth * MLX90640::frameHeight> frame {};
			int16_t minTemp = 0;
			int16_t maxTemp = 0;

			size_t fileIndex = 0;

		protected:
			void onRender(Renderer* renderer, const Rectangle& bounds) override;

		private:
			GalleryView* _galleryView = nullptr;
	};

	class GalleryView : public Selector {
		public:
			GalleryView();
			~GalleryView() override;

			constexpr static uint8_t itemGap = 2;
			constexpr static uint8_t itemsPerRow = 4;
			constexpr static uint8_t itemWidth = (Config::display::resolution.getWidth() - (itemsPerRow - 1) * itemGap) / itemsPerRow;
			constexpr static uint8_t itemHeight = itemWidth * MLX90640::frameHeight / MLX90640::frameWidth;
			constexpr static uint8_t itemsPerColumn = (Config::display::resolution.getHeight() + itemGap) / (itemHeight + itemGap);
			constexpr static uint8_t itemsPerPage = itemsPerRow * itemsPerColumn;

			void deleteSelectedGalleryItem();

			std::vector<std::string> fileNames {};
			int32_t fileFromIndex = 0;
			int32_t fileSelectedIndex = 0;

			void updateFilenames();

		protected:
			void onEventAfterChildren(Event* event) override;
			void onRender(Renderer* renderer, const Rectangle& bounds) override;

		private:
			constexpr static auto _logTag = "Gallery";

			static int32_t _lastFileFromIndex;
			static int32_t _lastFileSelectedIndex;

			WrapLayout _itemsLayout {};
			GalleryThermalView _thermalView {};

			void updateSelectorIndexFromFileIndex();

			void updateItemViews();
	};
}