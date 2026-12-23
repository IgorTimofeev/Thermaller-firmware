#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Menu/MenuPage.hpp"

namespace pizda {
	class Menu : public Layout {
		public:
			Menu();
			~Menu() override;

			void fromRoute();

		private:
			RectangularShape _backgroundRectangle {};

			MenuPage* _menuPage = nullptr;

			void setPage(MenuPage* page);
	};
}