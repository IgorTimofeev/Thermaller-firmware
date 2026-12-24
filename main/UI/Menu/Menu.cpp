#include "UI/Menu/Menu.hpp"

#include <span>
#include <functional>
#include <optional>

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Theme.hpp"
#include "UI/Menu/MenuRoute.hpp"
#include "UI/Menu/MenuItem.hpp"

#include "UI/Menu/Generic/PaletteMenuPage.hpp"

#include "UI/Menu/Measurement/CaptureModeMenuPage.hpp"
#include "UI/Menu/Measurement/HistogramMenuPage.hpp"
#include "UI/Menu/Measurement/ReflectedTemperatureSensorMenuPage.hpp"
#include "UI/Menu/Measurement/SpotsMenuPage.hpp"
#include "UI/Menu/Measurement/MeasurementMenuPage.hpp"
#include "UI/Menu/Measurement/MeasurementBoundsMenuPage.hpp"
#include "UI/Menu/Measurement/SettingsMenuPage.hpp"
#include "UI/Menu/Measurement/FrameProcessingSettingsMenuPage.hpp"
#include "UI/Menu/Measurement/InterfaceSettingsMenuPage.hpp"
#include "UI/Menu/Measurement/SensorSettingsMenuPage.hpp"
#include "UI/Menu/Measurement/OscillogramMenuPage.hpp"

#include "UI/Menu/Gallery/GalleryModeMenuPage.hpp"

#include "Thermaller.hpp"

namespace pizda {
	Menu::Menu() {
		// setMaxHeight(215);
		setVerticalAlignment(Alignment::end);

		// Background
		_backgroundRectangle.setFillColor(&Theme::bg1);
		*this += &_backgroundRectangle;

		// Item layout

	}

	Menu::~Menu() {
		if (_menuPage)
			delete _menuPage;
	}

	void Menu::fromRoute() {
		auto& th = Thermaller::getInstance();

		if (th.menuRouter.isEmpty())
			return;

		switch (*th.menuRouter.getRoute()) {
			case MenuRoute::capture: {
				setPage(new CaptureModeMenuPage());
				break;
			}
			case MenuRoute::settings: {
				setPage(new SettingsMenuPage());
				break;
			}
			case MenuRoute::settingsSensor: {
				setPage(new SensorSettingsMenuPage());
				break;
			}
			case MenuRoute::settingsInterface: {
				setPage(new InterfaceSettingsMenuPage());
				break;
			}
			case MenuRoute::settingsFrameProcessing: {
				setPage(new FrameProcessingSettingsMenuPage());
				break;
			}
			case MenuRoute::histogram: {
				setPage(new HistogramMenuPage());
				break;
			}
			case MenuRoute::reflectedTemperature: {
				setPage(new ReflectedTemperatureSensorMenuPage());
				break;
			}
			case MenuRoute::palette: {
				setPage(new PaletteMenuPage());
				break;
			}
			case MenuRoute::spots: {
				setPage(new SpotsMenuPage());
				break;
			}
			case MenuRoute::measurement: {
				setPage(new MeasurementMenuPage());
				break;
			}
			case MenuRoute::measurementBounds: {
				setPage(new MeasurementBoundsMenuPage());
				break;
			}
			case MenuRoute::oscillogram: {
				setPage(new OscillogramMenuPage());
				break;
			}
			case MenuRoute::gallery: {
				setPage(new GalleryModeMenuPage());
				break;
			}
			default: break;
		}
	}

	void Menu::setPage(MenuPage* page) {
		if (_menuPage) {
			*this -= _menuPage;
			delete _menuPage;
		}

		_menuPage = page;
		*this += _menuPage;
	}
}
