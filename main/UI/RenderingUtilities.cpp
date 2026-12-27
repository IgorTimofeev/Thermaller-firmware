#include <array>

#include "UI/RenderingUtilities.hpp"
#include "UI/Theme.hpp"
#include "Thermaller.hpp"

namespace pizda {
	void RenderingUtilities::renderBattery(Renderer* renderer, const Rectangle& bounds) {
		auto& th = Thermaller::getInstance();

		const int32_t batteryX = bounds.getX2() - batteryWidth - batteryMargin;
		const int32_t batteryY = bounds.getY() + batteryMargin;
		const int32_t batteryYCenter = batteryY + batteryHeight / 2;

		// Tip
		renderer->fillRectangle(
			Rectangle(batteryX + batteryWidth - batteryTipWidth, batteryYCenter - batteryTipHeight / 2, batteryTipWidth, batteryTipHeight),
			&Theme::bg1
		);

		// Body
		renderer->strokeRectangle(
			Rectangle(batteryX, batteryY, batteryWidth - batteryTipWidth, batteryHeight),
			&Theme::bg1
		);

		// Charge

		// static int32_t batteryChargeP = 0xFFFF;
		//
		// batteryChargeP -= 0xFFFF * 10 / 1000;
		//
		// if (batteryChargeP< 0)
		// 	batteryChargeP = 0xFFFF;
		//
		// const uint16_t batteryCharge = static_cast<uint16_t>(batteryChargeP);

		const auto batteryCharge = th.battery.getChargeUint16();
		const auto batteryChargeWidth = Math::divideRounding<int32_t>(static_cast<int32_t>(batteryCharge) * static_cast<int32_t>(batteryMaxChargeWidth), 0xFFFF);

		constexpr static std::array batteryChargeColorPairs {
			std::pair<const Color*, const Color*> { &Theme::batteryGood1, &Theme::batteryGood2 },
			std::pair<const Color*, const Color*> { &Theme::batteryNeutral1, &Theme::batteryNeutral2 },
			std::pair<const Color*, const Color*> { &Theme::batteryBad1, &Theme::batteryBad2 },
		};

		int32_t colorPairIndex;

		if (batteryCharge > 0xFFFF * 20 / 100) {
			colorPairIndex = 0;
		}
		else if (batteryCharge > 0xFFFF * 10 / 100) {
			colorPairIndex = 1;
		}
		else {
			colorPairIndex = 2;
		}

		renderer->fillRectangle(
			Rectangle(
				batteryX + batteryBodyThickness,
				batteryY + batteryBodyThickness,
				batteryChargeWidth,
				batteryHeight - batteryBodyThickness * 2
			),
			batteryChargeColorPairs[colorPairIndex].first
		);

		renderer->fillRectangle(
			Rectangle(
				batteryX + batteryBodyThickness + batteryChargeWidth,
				batteryY + batteryBodyThickness,
				batteryMaxChargeWidth - batteryChargeWidth,
				batteryHeight - batteryBodyThickness * 2
			),
			batteryChargeColorPairs[colorPairIndex].second
		);

		// Voltage
		const auto batteryVoltageMV = th.battery.getVoltageMV();

		std::array<char, 8> text;

		std::snprintf(
			text.data(),
			text.size(),
			"%d.%dV",
			static_cast<uint16_t>(batteryVoltageMV / 1'000),
			static_cast<uint16_t>(batteryVoltageMV % 1'000 / 100)
		);

		renderer->putText(
			Point(
				batteryX + (batteryWidth - batteryTipWidth) / 2 - Theme::fontSmall.getWidth(text.data()) / 2,
				batteryY + batteryHeight / 2 - Theme::fontSmall.getLineHeight() / 2
			),
			&Theme::fontSmall,
			&Theme::bg1,
			text.data()
		);
	}
}
