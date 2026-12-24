#pragma  once

#include <cstdint>

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

namespace pizda {
	using namespace YOBA;

	class RenderingUtilities {
		public:
			constexpr static uint8_t batteryMargin = 8;
			constexpr static uint8_t batteryWidth = 22;
			constexpr static uint8_t batteryHeight = 10;
			constexpr static uint8_t batteryTipWidth = 2;
			constexpr static uint8_t batteryTipHeight = 4;
			constexpr static uint8_t batteryBodyThickness = 1;
			constexpr static uint16_t batteryMaxChargeWidth = batteryWidth - batteryTipWidth - batteryBodyThickness * 2;

			static void renderBattery(Renderer* renderer, const Rectangle& bounds);
	};
}