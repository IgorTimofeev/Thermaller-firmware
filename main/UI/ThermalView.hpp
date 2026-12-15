#pragma once

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include <EMAFilter.hpp>

#include <esp_timer.h>

#include "Config.hpp"
#include "Theme.hpp"
#include "Hardware/MLX90640/MLX90640.hpp"

namespace pizda {
	using namespace YOBA;

	enum class ThermalPalette : uint8_t {
		hunting,
		ironbow,
		arctic,
		whiteHot,
		blackHot
	};

	class ThermalView : public Control {
		public:
			ThermalView();

		protected:
			void onTick() override;
			void onEvent(Event* event) override;
			void onRender(Renderer* renderer, const Rectangle& bounds) override;

		private:
			constexpr static int16_t _MLXShittyTemperature = std::numeric_limits<int16_t>::min();
			constexpr static uint16_t _MLXFramePixelSize = Config::Display::resolution.getWidth() / MLX90640::frameHeight;

			constexpr static auto _font = &Theme::fontSmall;
			constexpr static uint8_t _fontScale = 2;
			constexpr static uint8_t _textShadowOffset = 1;

			static void renderShadowedText(Renderer* renderer, const Point& position, const uint8_t fontScale, const Color* textColor, const Color* shadowColor, const std::string_view text);
			static void renderShadowedText(Renderer* renderer, const Point& position, const std::string_view text);

			class Spot {
				public:
					Point framePosition { -1, -1 };
					Vector2F screenPosition {};

					void interpolateScreenPosition(const float factor) {
						const auto targetX = Config::Display::resolution.getWidth() - _MLXFramePixelSize / 2 - framePosition.getY() * _MLXFramePixelSize;
						const auto targetY = Config::Display::resolution.getHeight() - _MLXFramePixelSize / 2 - framePosition.getX() * _MLXFramePixelSize;

						if (_initialized) {
							screenPosition.setX(EMAFilter::apply(screenPosition.getX(), targetX, factor));
							screenPosition.setY(EMAFilter::apply(screenPosition.getY(), targetY, factor));
						}
						else {
							screenPosition.setX(targetX);
							screenPosition.setY(targetX);

							_initialized = true;
						}
					}

				private:
					bool _initialized = false;

			};

			Spot _minSpot {};
			Spot _maxSpot {};
			Spot _manualSpot {};

			int64_t _interpolationTimeUs = 0;

			static float celsiusToFahrenheit(const float celsius) noexcept;
			static float celsiusToKelvin(const float celsius) noexcept;
			static float celsiusToSelectedUnit(const float celsius);

			void interpolate();
	};
}
