#pragma once

#include <span>
#include <cstdint>
#include <fstream>
#include <filesystem>

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "Theme.hpp"
#include "ThermalView.hpp"
#include "Hardware/MLX90640/MLX90640.hpp"
#include "Settings/Filesystem.hpp"

namespace pizda {
	using namespace YOBA;

	class GalleryItem : public SelectorItem {
		public:
			GalleryItem();

			void setup(const std::string_view pathValue);

			constexpr static uint8_t pixelSize = 2;
			std::array<int16_t, MLX90640::frameWidth * MLX90640::frameHeight> frame {};
			int16_t minTemp = MLX90640::maxMeasurableTemp;
			int16_t maxTemp = MLX90640::minMeasurableTemp;
			std::string path;

		protected:
			void onRender(Renderer* renderer, const Rectangle& bounds) override;
	};

	class GalleryView : public Selector {
		public:
			GalleryView();
			~GalleryView() override;

			void updateList();

			GalleryItem* getSelectedGalleryItem() const;
			void deleteSelectedGalleryItem();

		protected:
			void onEventBeforeChildren(Event* event) override;

		private:
			constexpr static auto _logTag = "Gallery";
			constexpr static uint8_t itemsPerRow = 5;
			constexpr static uint8_t itemsPerColumn = 5;
			constexpr static uint8_t itemsPerPage = itemsPerRow * itemsPerColumn;

			static int32_t _lastSelectedIndex;

			TextView _title {};
			WrapLayout _itemsLayout {};
			GalleryThermalView _thermalView {};

			void updateThermalViewFrame();
	};
}