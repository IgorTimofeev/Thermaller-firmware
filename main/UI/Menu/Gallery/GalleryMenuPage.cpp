#include "UI/Menu/Gallery/GalleryMenuPage.hpp"

#include "Thermaller.hpp"

namespace pizda {
	GalleryMenuPage::GalleryMenuPage() : MenuPage("Gallery") {
		// Delete
		deleteItem.setIcon(&Images::menuIconEmissivity);
		deleteItem.setText("Delete");
		deleteItem.setTextColor(&Theme::batteryBad1);

		deleteItem.setCallback([] {
			Application::getCurrent()->invokeLater([] {
				const auto& th = Thermaller::getInstance();
				const auto galleryView = dynamic_cast<GalleryView*>(th.page);
				galleryView->deleteSelectedGalleryItem();
			});
		});

		addItems({
			&deleteItem,
			&thermalItem,
			&closeItem
		});

		setSelectedIndex(0);
	}
}