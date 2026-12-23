#include "UI/Menu/Generic/PaletteMenuPage.hpp"

#include <utility>

#include "Thermaller.hpp"
#include "Hardware/MLX90640/MLX90640.hpp"

namespace pizda {
	PaletteTypeMenuItem::PaletteTypeMenuItem() {
		setText("Type");
		setIcon(&Images::menuIconPalette);
		setVariantCount(std::to_underlying(ThermalPalette::maxValue) + 1);
		setVariantIndex(std::to_underlying(Thermaller::getInstance().settings.palette));
	}

	void PaletteTypeMenuItem::onJoystickEvent(JoystickEvent* event) {
		VariantMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.palette = static_cast<ThermalPalette>(getVariantIndex());
		th.settings.writeLater();
	}

	const char* PaletteTypeMenuItem::variantToString() {
		switch (static_cast<ThermalPalette>(getVariantIndex())) {
			case ThermalPalette::hunting: return "Hunting";
			case ThermalPalette::ironbow: return "Ironbow";
			case ThermalPalette::arctic: return "Arctic";
			case ThermalPalette::whiteHot: return "White hot";
			default: return "Black hot";
		}
	}

	IsothermMenuItem::IsothermMenuItem() {
		setText("Isotherm");
		setIcon(&Images::menuIconIsotherm);
		setMin(MLX90640::minMeasurableTemp);
		setMax(MLX90640::maxMeasurableTemp);
		setSmallStep(1);
		setBigStep(10);
		setValue(Thermaller::getInstance().settings.isotherm);
	}

	void IsothermMenuItem::onJoystickEvent(JoystickEvent* event) {
		IntMenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		auto& th = Thermaller::getInstance();
		th.settings.isotherm = getValue();
		th.settings.writeLater();
	}

	PaletteMenuPage::PaletteMenuPage() : MenuPage("Palette") {
		addItems({
			&paletteItem,
			&isothermItem,
			&histogramItem,
			&backItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t PaletteMenuPage::_lastSelectedIndex = 0;
}
