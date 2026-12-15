#include "UI/Menu/Pages/PaletteMenuPage.hpp"

#include <utility>

#include "Thermaller.hpp"

namespace pizda {
	PaletteMenuItem::PaletteMenuItem(const std::string_view text, const ThermalPalette palette) : _palette(palette) {
		setText(text);
	}

	ThermalPalette PaletteMenuItem::getRoute() const {
		return _palette;
	}

	void PaletteMenuItem::onJoystickEvent(JoystickEvent* event) {
		if (event->type != JoystickEventType::press)
			return;

		auto& th = Thermaller::getInstance();

		th.settings.palette = _palette;
		th.settings.writeLater();

		invalidate();
	}

	void PaletteMenuItem::onRender(Renderer* renderer, const Rectangle& bounds) {
		MenuItem::onRender(renderer, bounds);

		if (Thermaller::getInstance().settings.palette == _palette) {
			renderRightCircle(renderer, bounds, &Theme::green);
		}
	}

	PaletteMenuPage::PaletteMenuPage() : MenuPage("Palette") {
		addItems({
			&huntingItem,
			&ironbowItem,
			&arcticItem,
			&whiteHotItem,
			&blackHotItem,
			&backItem
		});

		setSelectedIndex(std::to_underlying(Thermaller::getInstance().settings.palette));
	}
}
