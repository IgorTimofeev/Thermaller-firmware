#include "UI/Menu/Menu.hpp"

#include <span>
#include <functional>

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Theme.hpp"
#include "UI/Menu/MenuRoute.hpp"
#include "UI/Menu/MenuItem.hpp"

#include "UI/Menu/Thermal/ThermalMenuPage.hpp"
#include "UI/Menu/Thermal/HistogramMenuPage.hpp"
#include "UI/Menu/Thermal/SensorMenuPage.hpp"
#include "UI/Menu/Thermal/ReflectedTemperatureSensorMenuPage.hpp"
#include "UI/Menu/Thermal/PaletteMenuPage.hpp"
#include "UI/Menu/Thermal/SpotsMenuPage.hpp"
#include "UI/Menu/Thermal/EnvironmentalMenuPage.hpp"
#include "UI/Menu/Thermal/MeasurementMenuPage.hpp"
#include "UI/Menu/Thermal/MeasurementBoundsMenuPage.hpp"
#include "UI/Menu/Gallery/GalleryMenuPage.hpp"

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

	MenuRoute Menu::getRoute() const {
		return _route;
	}

	void Menu::setRoute(const MenuRoute route) {
		_route = route;

		switch (_route) {
			case MenuRoute::thermal: {
				setPage(new ThermalMenuPage());
				break;
			}
			case MenuRoute::thermalSensor: {
				setPage(new SensorMenuPage());
				break;
			}
			case MenuRoute::thermalHistogram: {
				setPage(new HistogramMenuPage());
				break;
			}
			case MenuRoute::thermalReflectedTemperature: {
				setPage(new ReflectedTemperatureSensorMenuPage());
				break;
			}
			case MenuRoute::thermalPalette: {
				setPage(new PaletteMenuPage());
				break;
			}
			case MenuRoute::thermalSpots: {
				setPage(new SpotsMenuPage());
				break;
			}
			case MenuRoute::thermalEnvironmental: {
				setPage(new EnvironmentalMenuPage());
				break;
			}
			case MenuRoute::thermalMeasurement: {
				setPage(new MeasurementMenuPage());
				break;
			}
			case MenuRoute::thermalMeasurementBounds: {
				setPage(new MeasurementBoundsMenuPage());
				break;
			}
			case MenuRoute::gallery: {
				setPage(new GalleryMenuPage());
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
