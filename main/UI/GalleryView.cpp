#include <esp_log.h>
#include <algorithm>
#include <ranges>
#include <vector>

#include "UI/GalleryView.hpp"
#include "UI/ThermalView.hpp"
#include "Settings/GalleryFilesystem.hpp"
#include "Thermaller.hpp"
#include "Resources/Sounds.hpp"
#include "UI/RenderingUtilities.hpp"

namespace pizda {
	GalleryItemView::GalleryItemView(GalleryView* galleryView) : _galleryView(galleryView) {
		setSize(Size(GalleryView::itemWidth, GalleryView::itemHeight));
	}

	void GalleryItemView::load(const size_t fileIndexVal) {
		// ESP_LOGI("GalleryItem", "Loading %s", pathValue.data());

		fileIndex = fileIndexVal;

		GalleryFilesystem::read(
			_galleryView->fileNames[fileIndex].data(),
			{ reinterpret_cast<uint8_t*>(frame.data()), frame.size() * sizeof(int16_t) }
		);

		minTemp = std::numeric_limits<int16_t>::max();
		maxTemp = std::numeric_limits<int16_t>::min();

		for (const auto temp : frame) {
			if (temp < minTemp)
				minTemp = temp;

			if (temp > maxTemp)
				maxTemp = temp;
		}

		invalidate();
	}

	void GalleryItemView::onRender(Renderer* renderer, const Rectangle& bounds) {
		SelectorItem::onRender(renderer, bounds);

		const auto& th = Thermaller::getInstance();

		const auto maxMinTempDelta = maxTemp - minTemp;
		const int16_t isotherm = th.settings.isotherm * 10;
		const auto palette = ThermalView::getPaletteSpan(th.settings.palette);

		renderer->fillRectangle(bounds, &Theme::batteryBad1);

		constexpr static float pixelWidthF = static_cast<float>(GalleryView::itemWidth) / static_cast<float>(MLX90640::frameWidth);
		constexpr static float pixelHeightF = static_cast<float>(GalleryView::itemHeight) / static_cast<float>(MLX90640::frameHeight);

		size_t frameIndex = 0;

		for (size_t frameY = 0; frameY < MLX90640::frameHeight; frameY++) {
			for (size_t frameX = 0; frameX < MLX90640::frameWidth; frameX++) {
				renderer->fillRectangle(
					Rectangle(
						bounds.getX() + static_cast<int32_t>(static_cast<float>(frameX) * pixelWidthF),
						bounds.getY() + static_cast<int32_t>(static_cast<float>(frameY) * pixelHeightF),
						static_cast<uint16_t>(std::ceil(pixelWidthF)),
						static_cast<uint16_t>(std::ceil(pixelHeightF))
					),
					ThermalView::getPaletteColor(
						palette,
						minTemp,
						maxTemp,
						maxMinTempDelta,
						isotherm,
						frame[frameIndex]
					)
				);

				frameIndex++;
			}
		}

		if (isActive()) {
			renderer->strokeRectangle(
				bounds,
				&Theme::fg1
			);
		}
	}

	GalleryView::GalleryView() {
		_itemsLayout.setGap(itemGap);
		*this += &_itemsLayout;
		setItemLayout(&_itemsLayout);

		_thermalView.setVisible(false);
		*this += &_thermalView;
	}

	int32_t GalleryView::_lastFileFromIndex = 0;
	int32_t GalleryView::_lastFileSelectedIndex = 0;

	GalleryView::~GalleryView() {
		_lastFileSelectedIndex = fileFromIndex;
		_lastFileSelectedIndex = fileSelectedIndex;

		for (const auto child : _itemsLayout) {
			delete child;
		}
	}

	void GalleryView::onEventAfterChildren(Event* event) {
		Layout::onEventAfterChildren(event);

		const auto je = event->as<JoystickEvent>();

		if (!je)
			return;

		auto& th = Thermaller::getInstance();

		if (je->type == JoystickEventType::hold) {
			th.menuRouter.clear();
			th.menuRouter.push(MenuRoute::gallery);
			th.fromMenuRoute();

			th.audioPlayer.play(&Sounds::feedback);
		}
		else if (je->type == JoystickEventType::release) {
			if (!fileNames.empty()) {
				if (_thermalView.isVisible()) {
					_thermalView.setVisible(false);
				}
				else {
					const auto galleryItem = dynamic_cast<GalleryItemView*>(getSelectedItem());

					_thermalView.frame = galleryItem->frame;
					_thermalView.resetManualSpot();
					_thermalView.setVisible(true);
				}

				th.audioPlayer.play(&Sounds::feedback);
			}
		}
		else {
			const int32_t selectionX = fileSelectedIndex % itemsPerRow;
			const int32_t selectionY = fileSelectedIndex / itemsPerRow;

			const auto pizda = [this, &th](const int32_t x, const int32_t y) {
				if (x < 0 || x >= itemsPerRow)
					return;

				const int32_t selectionPageIndex = fileSelectedIndex / itemsPerPage;

				// File index
				int32_t newFileSelectedIndex = y * itemsPerRow + x;

				if (newFileSelectedIndex < 0 || newFileSelectedIndex > fileNames.size() - 1) {
					return;
				}

				if (newFileSelectedIndex != fileSelectedIndex)
					fileSelectedIndex = newFileSelectedIndex;

				// Page index
				const int32_t newPageIndex = fileSelectedIndex / itemsPerPage;

				if (newPageIndex != selectionPageIndex) {
					fileFromIndex = newPageIndex * itemsPerPage;
					updateItemViews();
				}

				updateSelectorIndexFromFileIndex();

				th.audioPlayer.play(&Sounds::feedback);
			};

			if (je->type == JoystickEventType::left) {
				pizda(selectionX - 1, selectionY);
			}
			else if (je->type == JoystickEventType::right) {
				pizda(selectionX + 1, selectionY);
			}
			else if (je->type == JoystickEventType::up) {
				pizda(selectionX, selectionY - 1);
			}
			else if (je->type == JoystickEventType::down) {
				pizda(selectionX, selectionY + 1);
			}
		}

		event->setHandled(true);
	}

	void GalleryView::onRender(Renderer* renderer, const Rectangle& bounds) {
		Selector::onRender(renderer, bounds);

		RenderingUtilities::renderBattery(renderer, bounds);
	}

	void GalleryView::updateFilenames() {
		// Obtaining file list
		fileNames.clear();
		fileNames.reserve(itemsPerPage);

		std::error_code ec;

		for (const auto& entry : fs::directory_iterator(Paths::gallery, ec)) {
			if (!entry.is_regular_file(ec))
				continue;

			fileNames.push_back(entry.path().filename().string());
		}

		// Sorting by name, desc
		std::ranges::sort(fileNames, std::ranges::greater {});

		_itemsLayout.removeAndDeleteChildren();

		// Creating ItemViews
		for (size_t i = 0; i < std::min<size_t>(fileNames.size(), itemsPerPage); ++i) {
			const auto itemView = new GalleryItemView(this);
			addItem(itemView);
		}

		updateItemViews();
		updateSelectorIndexFromFileIndex();
	}

	void GalleryView::updateItemViews() {
		size_t fileIndex = fileFromIndex;

		for (const auto child : _itemsLayout) {
			const auto itemView = dynamic_cast<GalleryItemView*>(child);

			if (fileIndex < fileNames.size()) {
				itemView->load(fileIndex);
				itemView->setVisible(true);

				fileIndex++;
			}
			else {
				itemView->setVisible(false);
			}
		}
	}

	void GalleryView::updateSelectorIndexFromFileIndex() {
		setSelectedIndex(fileSelectedIndex - fileFromIndex);
	}

	void GalleryView::deleteSelectedGalleryItem() {
		if (fileNames.empty())
			return;

		GalleryFilesystem::remove(fileNames[fileSelectedIndex].data());

		fileNames.erase(fileNames.begin() + fileSelectedIndex);

		// Updating selection
		if (fileSelectedIndex > fileNames.size() - 1) {
			fileSelectedIndex = fileNames.size() - 1;
			fileFromIndex = fileSelectedIndex / itemsPerPage * itemsPerPage;
		}

		updateItemViews();
		updateSelectorIndexFromFileIndex();
	}
}
