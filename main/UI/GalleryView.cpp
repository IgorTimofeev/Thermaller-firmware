#include <esp_log.h>
#include <algorithm>
#include <ranges>

#include "UI/GalleryView.hpp"
#include "UI/ThermalView.hpp"
#include "Settings/GalleryFilesystem.hpp"
#include "Thermaller.hpp"
#include "Resources/Sounds.hpp"

namespace pizda {
	GalleryItem::GalleryItem() {
		setSize(Size(
			MLX90640::frameHeight * pixelSize,
			MLX90640::frameWidth * pixelSize
		));
	}

	void GalleryItem::setup(const std::string_view pathValue) {
		// ESP_LOGI("GalleryItem", "Loading %s", pathValue.data());

		path = pathValue;

		GalleryFilesystem::read(
			path.data(),
			{ reinterpret_cast<uint8_t*>(frame.data()), frame.size() * sizeof(int16_t) }
		);

		for (const auto temp : frame) {
			if (temp < minTemp)
				minTemp = temp;

			if (temp > maxTemp)
				maxTemp = temp;
		}
	}

	void GalleryItem::onRender(Renderer* renderer, const Rectangle& bounds) {
		SelectorItem::onRender(renderer, bounds);

		const auto& th = Thermaller::getInstance();

		const auto x2 = bounds.getX2();
		const auto y2 = bounds.getY2();
		const auto maxMinTempDelta = maxTemp - minTemp;
		const int16_t isotherm = th.settings.isotherm * 10;
		const auto palette = ThermalView::getPaletteSpan(th.settings.palette);

		renderer->fillRectangle(bounds, &Theme::batteryBad1);

		size_t frameIndex = 0;

		Rectangle pBounds { 0, 0, pixelSize, pixelSize};

		for (size_t frameY = 0; frameY < MLX90640::frameHeight; frameY++) {
			pBounds.setX(x2 - pixelSize - frameY * pixelSize + 1);

			for (size_t frameX = 0; frameX < MLX90640::frameWidth; frameX++) {
				pBounds.setY(y2 - pixelSize - frameX * pixelSize + 1);

				renderer->fillRectangle(
					pBounds,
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
			renderer->strokeRectangle(bounds, &Theme::fg1);
		}
	}

	GalleryView::GalleryView() {
		_itemsLayout.setGap(0);
		*this += &_itemsLayout;
		setItemLayout(&_itemsLayout);

		_title.setFont(&Theme::fontNormal);
		_title.setTextColor(&Theme::fg1);
		_title.setText("Gallery");
		*this += &_title;

		_thermalView.setVisible(false);
		*this += &_thermalView;
	}

	int32_t GalleryView::_lastSelectedIndex = 0;

	GalleryView::~GalleryView() {
		_lastSelectedIndex = getSelectedIndex();

		for (const auto child : _itemsLayout)
			delete child;
	}

	void GalleryView::onEventAfterChildren(Event* event) {
		Layout::onEventAfterChildren(event);

		const auto je = event->as<JoystickEvent>();

		if (!je)
			return;

		auto& th = Thermaller::getInstance();

		const auto pizda = [this, &th](const int32_t index) {
			setSelectedIndex(std::clamp<int32_t>(index, 0, _itemsLayout.getChildrenCount() - 1));
			th.audioPlayer.play(&Sounds::feedback);
		};

		if (je->type == JoystickEventType::hold) {
			th.setMenuRoute(MenuRoute::gallery);
			th.audioPlayer.play(&Sounds::feedback);
		}
		else if (je->type == JoystickEventType::left) {
			if (getSelectedIndex() % itemsPerRow > 0) {
				pizda(getSelectedIndex() - 1);
			}
		}
		else if (je->type == JoystickEventType::right) {
			if (getSelectedIndex() % itemsPerRow < itemsPerRow - 1) {
				pizda(getSelectedIndex() + 1);
			}
		}
		else if (je->type == JoystickEventType::down) {
			if (_itemsLayout.getChildrenCount() - getSelectedIndex() > itemsPerRow) {
				pizda(getSelectedIndex() + itemsPerRow);
			}
		}
		else if (je->type == JoystickEventType::up) {
			if (getSelectedIndex() >= itemsPerRow) {
				pizda(getSelectedIndex() - itemsPerRow);
			}
		}
		else if (je->type == JoystickEventType::release) {
			if (_thermalView.isVisible()) {
				_thermalView.setVisible(false);
			}
			else {
				const auto galleryItem = getSelectedGalleryItem();

				_thermalView.frame = galleryItem->frame;
				_thermalView.resetManualSpot();
				_thermalView.setVisible(true);
			}

			th.audioPlayer.play(&Sounds::feedback);
		}

		event->setHandled(true);
	}

	void GalleryView::updateList() {
		_itemsLayout.removeAndDeleteChildren();

		std::error_code ec;
		fs::directory_iterator it(Paths::gallery, ec);

		if (ec) {
			ESP_LOGE(_logTag, "Failed to iterate dir %s", Paths::gallery);
			return;
		}

		for (const auto& entry : it) {
			const auto item = new GalleryItem();
			item->setup(entry.path().string());
			_itemsLayout += item;

			if (_itemsLayout.getChildrenCount() >= itemsPerPage) {
				break;
			}
		}

		setSelectedIndex(std::min<int32_t>(_lastSelectedIndex, _itemsLayout.getChildrenCount() - 1));
	}

	GalleryItem* GalleryView::getSelectedGalleryItem() const {
		return dynamic_cast<GalleryItem*>(getSelectedItem());
	}

	void GalleryView::deleteSelectedGalleryItem() {
		auto itemIndex = getSelectedIndex();
		const auto item = getSelectedGalleryItem();

		removeItemAt(itemIndex);
		fs::remove(item->path.data());
		delete item;

		// Updating selection
		if (itemIndex > _itemsLayout.getChildrenCount() - 1)
			itemIndex = _itemsLayout.getChildrenCount() - 1;

		setSelectedIndex(itemIndex);
		updateSelection();
	}
}
