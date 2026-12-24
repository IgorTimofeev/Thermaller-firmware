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
#include "Settings/Settings.hpp"

namespace pizda {
	using namespace YOBA;

	class ThermalView : public Control {
		public:
			ThermalView();

			std::span<int16_t> frame {};

			int16_t minFrameTemp = 0;
			int16_t maxFrameTemp = 0;

			int16_t minHistogramTemp = 0;
			int16_t maxHistogramTemp = 0;

			static std::span<const RGB565Color> getPaletteSpan(const ThermalPalette palette);

			static const Color* getPaletteColor(
				const std::span<const RGB565Color> palette,
				const int16_t histogramMinTemp,
				const int16_t histogramMaxTemp,
				const int16_t histogramMaxMinDelta,
				const int16_t isotherm,
				int16_t temp
			);

			void resetManualSpot();

		protected:
			constexpr static uint16_t _framePixelSize = Config::display::resolution.getWidth() / MLX90640::frameWidth;

			constexpr static auto _labelFont = &Theme::fontSmall;
			constexpr static uint8_t _labelFontScale = 2;
			constexpr static uint8_t _textShadowOffset = 1;

			bool enableSpotsInterpolation = true;
			bool enableOscillogram = true;

			void onTick() override;
			void onEvent(Event* event) override;
			void onRender(Renderer* renderer, const Rectangle& bounds) override;

			static float celsiusToFahrenheit(const float celsius) noexcept;
			static float celsiusToKelvin(const float celsius) noexcept;
			static float celsiusToSelectedUnit(const float celsius);

			static void renderShadowedText(Renderer* renderer, const Point& position, const uint8_t fontScale, const Color* textColor, const Color* shadowColor, const std::string_view text);
			static void renderShadowedText(Renderer* renderer, const Point& position, const std::string_view text);

			class Spot {
				public:
					size_t frameIndex = 0;
					int16_t temp = 0;
					Vector2F screenPosition {};

					static Point framePositionToScreen(const uint8_t frameX, const uint8_t frameY) {
						return {
							frameX * _framePixelSize + _framePixelSize / 2,
							frameY * _framePixelSize + _framePixelSize / 2
						};
					}

					void updateScreenPositionDirectly() {
						uint8_t frameX, frameY;
						MLX90640::indexToPosition(frameIndex, frameX, frameY);

						screenPosition = framePositionToScreen(frameX, frameY);
					}

					void interpolateScreenPosition(const float factor) {
						if (_initialized) {
							uint8_t frameX, frameY;
							MLX90640::indexToPosition(frameIndex, frameX, frameY);

							const auto targetPosition = framePositionToScreen(frameX, frameY);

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

			int64_t _spotsInterpolationTimeUs = 0;

			std::array<int16_t, Config::display::resolution.getWidth() + 1> _oscillogramHistory {};
			size_t _oscillogramIndex = 0;
			int64_t _oscillogramTimeUs = 0;
	};

	class MLXThermalView : public ThermalView {
		public:
			MLXThermalView();

		protected:
			void onEvent(Event* event) override;
			void onRender(Renderer* renderer, const Rectangle& bounds) override;

		private:
			std::array<int16_t, MLX90640::frameWidth * MLX90640::frameHeight> _frameCopy {};

			constexpr static uint32_t _shutterIntervalUs = 160'000;
			int64_t _shutterTimeUs = 0;
	};

	class GalleryThermalView : public ThermalView {
		public:
			GalleryThermalView();

		protected:
			void onEvent(Event* event) override;
	};
}
