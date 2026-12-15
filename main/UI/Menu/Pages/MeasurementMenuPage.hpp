#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Menu/MenuPage.hpp"
#include "UI/Menu/MenuItem.hpp"
#include "UI/Menu/MenuRoute.hpp"

namespace pizda {
	class MeasurementMenuPage : public MenuPage {
		public:
			MeasurementMenuPage();

			RouteMenuItem spotsItem { "Spots", MenuRoute::spots };
			RouteMenuItem boundsItem { "Bounds", MenuRoute::measurementBounds };
			RouteMenuItem backItem { "Back", MenuRoute::main };

		private:
			static uint8_t _lastSelectedIndex;
	};
}