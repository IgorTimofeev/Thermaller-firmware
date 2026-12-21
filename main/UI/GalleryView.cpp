#include <esp_log.h>
#include <algorithm>

#include "UI/GalleryView.hpp"
#include "Settings/Filesystem.hpp"
#include "Thermaller.hpp"
#include "Resources/Sounds.hpp"

namespace pizda {
	GalleryItem::GalleryItem() {
		setSize(Size(MLX90640::frameHeight * pixelSize, MLX90640::frameWidth * pixelSize));
	}

	void GalleryItem::setup(const std::string_view pathValue) {
		ESP_LOGI("GalleryItem", "Loading %s", pathValue.data());

		path = pathValue;

		Filesystem::readFile(path.data(),{ reinterpret_cast<uint8_t*>(frame.data()), frame.size() * sizeof(int16_t) });

		for (const auto temp : frame) {
			if (temp < minTemp)
				minTemp = temp;

			if (temp > maxTemp)
				maxTemp = temp;
		}
	}

	void GalleryItem::onRender(Renderer* renderer, const Rectangle& bounds) {
		SelectorItem::onRender(renderer, bounds);

		const auto x2 = bounds.getX2();
		const auto y2 = bounds.getY2();
		const auto& th = Thermaller::getInstance();
		const auto maxMinTempDelta = maxTemp - minTemp;

		renderer->fillRectangle(bounds, &Theme::batteryBad1);

		size_t frameIndex = 0;
		int16_t temp;

		const auto palette = th.settings.getPaletteSpan();
		size_t paletteIndex;

		Rectangle pBounds { 0, 0, pixelSize, pixelSize};

		for (size_t frameY = 0; frameY < MLX90640::frameHeight; frameY++) {
			pBounds.setX(x2 - pixelSize - frameY * pixelSize + 1);

			for (size_t frameX = 0; frameX < MLX90640::frameWidth; frameX++) {
				temp = frame[frameIndex];
				paletteIndex = (temp - minTemp) * palette.size() / maxMinTempDelta;

				if (paletteIndex >= palette.size())
					paletteIndex = palette.size() - 1;

				pBounds.setY(y2 - pixelSize - frameX * pixelSize + 1);

				renderer->fillRectangle(
					pBounds,
					&palette[paletteIndex]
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
	}

	GalleryView::~GalleryView() {
		for (const auto child : _itemsLayout)
			delete child;
	}

	void GalleryView::onSelected() {
		updateList();
	}

	void GalleryView::onEventBeforeChildren(Event* event) {
		Layout::onEventBeforeChildren(event);

		const auto je = event->as<JoystickEvent>();

		if (!je)
			return;

		event->setHandled(true);

		auto& th = Thermaller::getInstance();

		if (je->type == JoystickEventType::hold) {
			th.setMenuRoute(MenuRoute::main);

			th.audioPlayer.play(&Sounds::feedback);
		}
		else if (je->type == JoystickEventType::left) {
			if (getSelectedIndex() % itemsPerRow > 0) {
				setSelectedIndex(getSelectedIndex() - 1);
				th.audioPlayer.play(&Sounds::feedback);
			}
		}
		else if (je->type == JoystickEventType::right) {
			if (getSelectedIndex() % itemsPerRow < itemsPerRow - 1) {
				setSelectedIndex(getSelectedIndex() - 1);
				th.audioPlayer.play(&Sounds::feedback);
			}
		}
		else if (je->type == JoystickEventType::down) {
			if (_itemsLayout.getChildrenCount() - getSelectedIndex() > itemsPerRow) {
				setSelectedIndex(getSelectedIndex() + itemsPerRow);
				th.audioPlayer.play(&Sounds::feedback);
			}
		}
		else if (je->type == JoystickEventType::up) {
			if (getSelectedIndex() >= itemsPerRow) {
				setSelectedIndex(getSelectedIndex() - itemsPerRow);
				th.audioPlayer.play(&Sounds::feedback);
			}
		}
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

		setSelectedIndex(0);
	}
}
