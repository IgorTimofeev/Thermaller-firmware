#include "UI/Menu/Gallery/GalleryMenuPage.hpp"

#include "Thermaller.hpp"

namespace pizda {
	GalleryMenuPage::GalleryMenuPage() : MenuPage("Gallery") {
		// Delete
		deleteItem.setIcon(&Images::menuIconEmissivity);
		deleteItem.setText("Delete");

		deleteItem.setCallback([] {

		});

		addItems({
			&deleteItem,
			&thermalItem,
			&closeItem
		});

		setSelectedIndex(0);
	}
}