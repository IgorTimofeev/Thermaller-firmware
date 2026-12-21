#pragma once

#include <span>
#include <array>

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include <EMAFilter.hpp>

#include <esp_timer.h>

#include "Config.hpp"
#include "Theme.hpp"
#include "Hardware/MLX90640/MLX90640.hpp"

namespace pizda {
	using namespace YOBA;

	class ThermalView : public Control {
		public:
			ThermalView();

			std::span<int16_t> frame {};

		protected:
			void onTick() override;
			void onEvent(Event* event) override;
			void onRender(Renderer* renderer, const Rectangle& bounds) override;

			constexpr static int16_t _frameShittyTemp = std::numeric_limits<int16_t>::min();
			constexpr static uint16_t _framePixelSize = Config::Display::resolution.getWidth() / MLX90640::frameHeight;

			constexpr static auto _font = &Theme::fontSmall;
			constexpr static uint8_t _fontScale = 2;
			constexpr static uint8_t _textShadowOffset = 1;

			bool copyFrameFromMLX = true;
			bool enableSpotsInterpolation = true;

			static int32_t frameXToScreen(const uint8_t frameX);
			static int32_t frameYToScreen(const uint8_t frameY);
			static Point framePointToScreen(const Point& framePosition);

			static float celsiusToFahrenheit(const float celsius) noexcept;
			static float celsiusToKelvin(const float celsius) noexcept;
			static float celsiusToSelectedUnit(const float celsius);

			static void renderShadowedText(Renderer* renderer, const Point& position, const uint8_t fontScale, const Color* textColor, const Color* shadowColor, const std::string_view text);
			static void renderShadowedText(Renderer* renderer, const Point& position, const std::string_view text);

			class Spot {
				public:
					Point framePosition { -1, -1 };
					Vector2F screenPosition {};

					void updateScreenPositionDirectly() {
						screenPosition = framePointToScreen(framePosition);
					}

					void interpolateScreenPosition(const float factor) {
						if (_initialized) {
							const auto targetPosition = framePointToScreen(framePosition);

							screenPosition.setX(EMAFilter::apply(screenPosition.getX(), targetPosition.getX(), factor));
							screenPosition.setY(EMAFilter::apply(screenPosition.getY(), targetPosition.getY(), factor));
						}
						else {
							updateScreenPositionDirectly();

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

			constexpr static uint32_t _shutterIntervalUs = 160'000;
			int64_t _shutterTimeUs = 0;

			void interpolate();
	};

	class MLXThermalView : public ThermalView {
		public:
			MLXThermalView();

		protected:
			void onEvent(Event* event) override;
			void onRender(Renderer* renderer, const Rectangle& bounds) override;

		private:
			std::array<int16_t, MLX90640::frameWidth * MLX90640::frameHeight> _frameCopy {};
	};

	class GalleryThermalView : public ThermalView {
		public:
			GalleryThermalView();

		protected:
			void onEvent(Event* event) override;
	};
}
