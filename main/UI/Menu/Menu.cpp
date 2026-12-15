#include "UI/Menu/Menu.hpp"

#include <span>
#include <functional>

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Theme.hpp"
#include "UI/Menu/MenuRoute.hpp"
#include "UI/Menu/MenuItem.hpp"

#include "UI/Menu/Pages/MainMenuPage.hpp"
#include "UI/Menu/Pages/HistogramMenuPage.hpp"
#include "UI/Menu/Pages/EmissivityMenuPage.hpp"
#include "UI/Menu/Pages/SensorMenuPage.hpp"
#include "UI/Menu/Pages/ReflectedTemperatureSensorMenuPage.hpp"
#include "UI/Menu/Pages/PersonalizationMenuPage.hpp"
#include "UI/Menu/Pages/PaletteMenuPage.hpp"
#include "UI/Menu/Pages/SpotsMenuPage.hpp"
#include "UI/Menu/Pages/EnvironmentalMenuPage.hpp"
#include "UI/Menu/Pages/MeasurementMenuPage.hpp"
#include "UI/Menu/Pages/MeasurementBoundsMenuPage.hpp"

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
			case MenuRoute::main: {
				setPage(new MainMenuPage());
				break;
			}
			case MenuRoute::sensor: {
				setPage(new SensorMenuPage());
				break;
			}
			case MenuRoute::emissivity: {
				setPage(new EmissivityMenuPage());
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
			case MenuRoute::personalization: {
				setPage(new PersonalizationMenuPage());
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
			case MenuRoute::environmental: {
				setPage(new EnvironmentalMenuPage());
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
