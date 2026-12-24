#include "UI/Menu/Gallery/GalleryModeMenuPage.hpp"

#include "Thermaller.hpp"

namespace pizda {
	GalleryModeMenuPage::GalleryModeMenuPage() : MenuPage("Gallery") {
		// Delete
		deleteItem.setIcon(&Images::menuIconDelete);
		deleteItem.setText("Delete");

		deleteItem.setCallback([] {
			Application::getCurrent()->invokeLater([] {
				const auto& th = Thermaller::getInstance();
				const auto galleryView = dynamic_cast<GalleryView*>(th.page);

				galleryView->deleteSelectedGalleryItem();
			});
		});

		addItems({
			&captureModeItem,
			&deleteItem,
			&paletteItem,
			&closeItem
		});

		setupWidthSelectedIndex(&_lastSelectedIndex);
	}

	uint8_t GalleryModeMenuPage::_lastSelectedIndex = 0;
}