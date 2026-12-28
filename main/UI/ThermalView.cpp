#include <ranges>
#include <span>
#include <array>
#include <inttypes.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include <esp_timer.h>

#include "Thermaller.hpp"
#include "UI/ThermalView.hpp"
#include "UI/Theme.hpp"
#include "UI/RenderingUtilities.hpp"
#include "Resources/Sounds.hpp"
#include "Hardware/Joystick/Joystick.hpp"
#include "Settings/GalleryFilesystem.hpp"
#include "Settings/Settings.hpp"

namespace pizda {
	ThermalView::ThermalView() {
		resetManualSpot();
	}

	std::span<const RGB565Color> ThermalView::getPaletteSpan(const ThermalPalette palette) {
		std::span<const RGB565Color> result;

		switch (palette) {
			case ThermalPalette::hunting: result = Theme::thermalPaletteHunting; break;
			case ThermalPalette::ironbow: result = Theme::thermalPaletteIronbow; break;
			case ThermalPalette::arctic: result = Theme::thermalPaletteArctic; break;
			case ThermalPalette::whiteHot: result = Theme::thermalPaletteWhiteHot; break;
			case ThermalPalette::blackHot: result = Theme::thermalPaletteBlackHot; break;
		}

		return result;
	}

	const Color* ThermalView::getPaletteColor(
		const std::span<const RGB565Color> palette,
		const int16_t histogramMinTemp,
		const int16_t histogramMaxTemp,
		const int16_t histogramMaxMinDelta,
		const int16_t isotherm,
		int16_t temp
	) {
		if (histogramMaxMinDelta == 0)
			return &palette[0];

		temp = std::clamp(temp, histogramMinTemp, histogramMaxTemp);

		if (temp >= isotherm)
			return &Theme::isotherm;

		size_t paletteIndex = (temp - histogramMinTemp) * palette.size() / histogramMaxMinDelta;

		if (paletteIndex >= palette.size())
			paletteIndex = palette.size() - 1;

		return &palette[paletteIndex];
	}

	void ThermalView::resetManualSpot() {
		const auto& th = Thermaller::getInstance();

		_manualSpot.frameIndex = MLX90640::positionToIndex(
			MLX90640::frameWidth / 2,
			MLX90640::frameHeight / 2 + getMeasurementBoundsYOffset()
		);

		_manualSpot.updateScreenPositionDirectly();
	}

	void ThermalView::onTick() {
		Control::onTick();

		invalidate();
	}

	void ThermalView::onEvent(Event* event) {
		Control::onEvent(event);

		const auto joystickEvent = event->as<JoystickEvent>();

		if (!joystickEvent)
			return;

		auto& th = Thermaller::getInstance();

		if (th.settings.spots.manual) {
			const auto setManualSpot = [this, &th, event](const int16_t frameX, const int16_t frameY) {
				_manualSpot.frameIndex = MLX90640::positionToIndex(
					std::clamp<int32_t>(frameX, 0, MLX90640::frameWidth - 1),
					std::clamp<int32_t>(frameY, 0, MLX90640::frameHeight - 1)
				);

				_manualSpot.updateScreenPositionDirectly();

				th.audioPlayer.play(&Sounds::feedback);
				event->setHandled(true);
			};

			uint8_t frameX, frameY;
			MLX90640::indexToPosition(_manualSpot.frameIndex, frameX, frameY);

			if (joystickEvent->type == JoystickEventType::up) {
				setManualSpot(
					frameX,
					frameY - 1
				);
			}
			else if (joystickEvent->type == JoystickEventType::down) {
				setManualSpot(
					frameX,
					frameY + 1
				);
			}
			else if (joystickEvent->type == JoystickEventType::left) {
				setManualSpot(
					frameX - 1,
					frameY
				);
			}
			else if (joystickEvent->type == JoystickEventType::right) {
				setManualSpot(
					frameX + 1,
					frameY
				);
			}
		}
	}

	void ThermalView::onRender(Renderer* renderer, const Rectangle& bounds) {
		auto& th = Thermaller::getInstance();

		// Keeping this shit for later use
		const auto x2 = bounds.getX2();
		const auto y2 = bounds.getY2();
		const auto& center = bounds.getCenter();
		std::array<char, 32> text;

		minFrameTemp = std::numeric_limits<int16_t>::max();
		maxFrameTemp = std::numeric_limits<int16_t>::min();

		_minSpot.frameIndex = 0;
		_minSpot.temp = std::numeric_limits<int16_t>::max();

		_maxSpot.frameIndex = 0;
		_maxSpot.temp = std::numeric_limits<int16_t>::min();

		const uint8_t measurementBoundsFrameX = std::clamp<int32_t>(
			MLX90640::frameWidth / 2 - th.settings.measurementBounds.width / 2,
			0,
			MLX90640::frameWidth
		);

		const uint8_t measurementBoundsFrameY = std::clamp<int32_t>(
			MLX90640::frameHeight / 2 - th.settings.measurementBounds.height / 2 + getMeasurementBoundsYOffset(),
			0,
			MLX90640::frameHeight
		);

		const uint8_t measurementBoundsFrameX2 = std::clamp<int32_t>(
			measurementBoundsFrameX + th.settings.measurementBounds.width - 1,
			0,
			MLX90640::frameWidth
		);

		const uint8_t measurementBoundsFrameY2 = std::clamp<int32_t>(
			measurementBoundsFrameY + th.settings.measurementBounds.height - 1,
			0,
			MLX90640::frameHeight
		);

		// Processing frame - computing histogram range, determining spot temperatures
		{
			size_t frameIndex = 0;
			int16_t frameTemp;

			for (size_t frameY = 0; frameY < MLX90640::frameHeight; frameY++) {
				for (size_t frameX = 0; frameX < MLX90640::frameWidth; frameX++) {
					frameTemp = frame[frameIndex];

					// Histogram min / max
					if (frameTemp < minFrameTemp)
						minFrameTemp = frameTemp;

					if (frameTemp > maxFrameTemp)
						maxFrameTemp = frameTemp;

					// Spots min / max
					if (
						frameX >= measurementBoundsFrameX
						&& frameY >= measurementBoundsFrameY
						&& frameX <= measurementBoundsFrameX2
						&& frameY <= measurementBoundsFrameY2
					) {
						if (frameTemp < _minSpot.temp) {
							_minSpot.frameIndex = frameIndex;
							_minSpot.temp = frameTemp;
						}

						if (frameTemp > _maxSpot.temp) {
							_maxSpot.frameIndex = frameIndex;
							_maxSpot.temp = frameTemp;
						}
					}

					frameIndex++;
				}
			}
		}

		// Applying histogram range
		if (th.settings.histogram.rangeAuto) {
			minHistogramTemp = minFrameTemp;
			maxHistogramTemp = maxFrameTemp;
		}
		else {
			minHistogramTemp = th.settings.histogram.rangeMin * 10;
			maxHistogramTemp = th.settings.histogram.rangeMax * 10;
		}

		// Updating manual spot temp
		_manualSpot.temp = frame[_manualSpot.frameIndex];

		const auto histogramMaxMinDelta = maxHistogramTemp - minHistogramTemp;

		// Updating spot positions
		if (enableSpotsInterpolation) {
			const auto delaTimeUs = esp_timer_get_time() - _spotsInterpolationTimeUs;

			const auto factor = EMAFilter::getDeltaTimeUsFactor(0.9f, delaTimeUs);
			_minSpot.interpolateScreenPosition(factor);
			_maxSpot.interpolateScreenPosition(factor);

			_spotsInterpolationTimeUs = esp_timer_get_time();
		}
		else {
			_minSpot.updateScreenPositionDirectly();
			_maxSpot.updateScreenPositionDirectly();
		}

		// Determining which palette to use
		const auto palette = getPaletteSpan(th.settings.palette);
		const int16_t isotherm = th.settings.isotherm * 10;

		// Frame
		{
			// Interpolation is SOOO FREAKING SLOW, even with direct pixel buffer access
			// Totally not recommended, -nan/10 experience
			if (th.settings.interpolation) {
				// Pre-calculated LUT with rounded weights for interpolation using factor of 256
				// Later values will be shifted using >> 8 for FAST AS FUCK rendering
				//
				// Since we have 10 screen pixels in frame pixel, we should use something like
				// float ratio = subPixelX / 10.f;
				//
				// But we can replace this shit with LUT of weights and use integers for faster rendering
				// The final interpolated temperature values will be shifted using >> 8 to get rid of 256
				static const uint16_t weightsP[_framePixelSize] = { 0, 26, 51, 77, 102, 128, 154, 179, 205, 230 }; // ratio * 256
				static const uint16_t weightsN[_framePixelSize] = { 256, 230, 205, 179, 154, 128, 102, 77, 51, 26 }; // (1 - ratio) * 256

				// Copying entire frame to get rid of range checks in loop
				int16_t interpolationFrame[MLX90640::frameHeight + 1][MLX90640::frameWidth + 1];

				for (uint8_t y = 0; y < MLX90640::frameHeight; ++y) {
				    for (uint8_t x = 0; x < MLX90640::frameWidth; ++x) {
				        interpolationFrame[y][x] = frame[y * MLX90640::frameWidth + x];
				    }

				    // Duplicating last column
				    interpolationFrame[y][MLX90640::frameWidth] = interpolationFrame[y][MLX90640::frameWidth - 1];
				}

				// Duplicating last row
				for (uint8_t x = 0; x <= MLX90640::frameWidth; ++x) {
				    interpolationFrame[MLX90640::frameHeight][x] = interpolationFrame[MLX90640::frameHeight - 1][x];
				}

				// Interpolation itself
				for (uint8_t frameY = 0; frameY < MLX90640::frameHeight; ++frameY) {
				    for (uint8_t subPixelY = 0; subPixelY < _framePixelSize; ++subPixelY) {
				    	// Taking weights for current row
				        const auto weightYN = weightsN[subPixelY];
				        const auto weightYP = weightsP[subPixelY];

				        for (uint8_t frameX = 0; frameX < MLX90640::frameWidth; ++frameX) {

				        	// Taking 4 adjacent points
				            const int32_t t11 = interpolationFrame[frameY][frameX];
				            const int32_t t21 = interpolationFrame[frameY][frameX + 1];
				            const int32_t t12 = interpolationFrame[frameY + 1][frameX];
				            const int32_t t22 = interpolationFrame[frameY + 1][frameX + 1];

							// const float tIValue =
							//       (1 - tIRatioX) * (1 - tIRatioY) * t11
							//       + tIRatioX * (1 - tIRatioY) * t21
							//       + (1 - tIRatioX) * tIRatioY * t12
							//       + tIRatioX * tIRatioY * t22;

				        	// Pre-calculating vertical values for this pair of columns
				        	// Shifting >> 8 removes factor of 256 from weights LUT
				        	const int32_t col1 = (t11 * weightYN + t12 * weightYP) >> 8;
				        	const int32_t col2 = (t21 * weightYN + t22 * weightYP) >> 8;

				            for (uint8_t subPixelX = 0; subPixelX < _framePixelSize; ++subPixelX) {
				            	const auto interpolatedTemperature = static_cast<int16_t>((col1 * weightsN[subPixelX] + col2 * weightsP[subPixelX]) >> 8);

				            	renderer->setPixel(
				            		Point(
				            			frameX * _framePixelSize + subPixelX,
				            			frameY * _framePixelSize + subPixelY
				            		),
				            		getPaletteColor(
				            			palette,
				            			minHistogramTemp,
				            			maxHistogramTemp,
				            			histogramMaxMinDelta,
				            			isotherm,
				            			interpolatedTemperature
				            		)
				            	);
				            }
				        }
				    }
				}
			}
			// Blazingly 🔥 fast 🚀 as diarrhea, HOLD THIS
			else {
				Rectangle pBounds { 0, 0, _framePixelSize, _framePixelSize};

				size_t frameIndex = 0;

				for (uint8_t frameY = 0; frameY < MLX90640::frameHeight; ++frameY) {
					pBounds.setY(bounds.getY() + frameY * _framePixelSize);

					for (uint8_t frameX = 0; frameX < MLX90640::frameWidth; ++frameX) {
						pBounds.setX(bounds.getX() + frameX * _framePixelSize);

						renderer->fillRectangle(
							pBounds,
							getPaletteColor(
								palette,
								minHistogramTemp,
								maxHistogramTemp,
								histogramMaxMinDelta,
								isotherm,
								frame[frameIndex]
							)
						);

						frameIndex++;
					}
				}
			}
		}

		constexpr static uint16_t oscillogramHeight = 36;

		// Histogram & battery indicator
		{
			constexpr static uint8_t histogramMargin = 8;
			constexpr static uint8_t histogramHeight = 8;
			constexpr static uint8_t histogramTextMargin = 5;

			int32_t histogramY;
			int32_t histogramTextY;

			if (enableOscillogram && th.settings.oscillogram.visible) {
				// histogramY = bounds.getY() + histogramMargin;
				// histogramTextY = histogramY + histogramHeight + histogramTextMargin;

				histogramY = y2 - histogramMargin - histogramHeight - oscillogramHeight;
				histogramTextY = histogramY - histogramTextMargin - _labelFont->getLineHeight(_labelFontScale);
			}
			else {
				histogramY = y2 - histogramMargin - histogramHeight;
				histogramTextY = histogramY - histogramTextMargin - _labelFont->getLineHeight(_labelFontScale);
			}

			// Histogram
			if (th.settings.histogram.visible) {
				const int32_t histogramX = bounds.getX() + histogramMargin;
				const uint16_t histogramWidth = bounds.getWidth() - histogramMargin * 2;
				const uint16_t histogramActiveWidth = histogramWidth - 2;
				constexpr static uint16_t histogramActiveHeight = histogramHeight - 2;

				renderer->strokeRectangle(
					Rectangle(histogramX, histogramY, histogramWidth, histogramHeight),
					&Theme::bg1
				);

				float histogramTemp = minHistogramTemp;
				const float histogramTempStep = static_cast<float>(histogramMaxMinDelta) / static_cast<float>(histogramActiveWidth);

				for (uint16_t i = 0; i < histogramActiveWidth; i++) {
					renderer->strokeVerticalLine(
						Point(histogramX + 1 + i, histogramY + 1),
						histogramActiveHeight,
						getPaletteColor(
							palette,
							minHistogramTemp,
							maxHistogramTemp,
							histogramMaxMinDelta,
							isotherm,
							histogramTemp
						)
					);

					histogramTemp += histogramTempStep;
				}

				// Texts

				// Left
				formatTemp(text, minHistogramTemp);

				const auto renderShadowedText = [renderer](const Point& position, const std::string_view text) {
					// Shadow
					renderer->putText(
						position + Point(_textShadowOffset, _textShadowOffset),
						_labelFont,
						_labelFontScale,
						&Theme::bg1,
						text
					);

					// Text
					renderer->putText(
						position,
						_labelFont,
						_labelFontScale,
						&Theme::fg1,
						text
					);
				};

				renderShadowedText(
					{
						histogramX,
						histogramTextY
					},
					text.data()
				);

				// Right
				formatTemp(text, maxHistogramTemp);

				renderShadowedText(
					{
						histogramX + histogramWidth - _labelFont->getWidth(_labelFontScale, text.data()),
						histogramTextY
					},
					text.data()
				);
			}

			// Rendering battery
			RenderingUtilities::renderBattery(renderer, bounds);
		}

		// Oscillogram
		if (enableOscillogram && th.settings.oscillogram.visible) {
			int16_t oscillogramTemp;

			// Selecting next oscillogram temperature
			switch (th.settings.oscillogram.source) {
				case SettingsOscillogramSource::min: oscillogramTemp = _minSpot.temp; break;
				case SettingsOscillogramSource::max: oscillogramTemp = _maxSpot.temp; break;
				default: oscillogramTemp = _manualSpot.temp; break;
			}

			uint32_t oscillogramIntervalUs;

			switch (th.settings.oscillogram.sampleRate) {
				case SettingsOscillogramSampleRate::hz0_25: oscillogramIntervalUs = 1'000'000 * 4; break;
				case SettingsOscillogramSampleRate::hz0_5: oscillogramIntervalUs = 1'000'000 * 2; break;
				case SettingsOscillogramSampleRate::hz1: oscillogramIntervalUs = 1'000'000 / 1; break;
				case SettingsOscillogramSampleRate::hz2: oscillogramIntervalUs = 1'000'000 / 2; break;
				case SettingsOscillogramSampleRate::hz4: oscillogramIntervalUs = 1'000'000 / 4; break;
				case SettingsOscillogramSampleRate::hz8: oscillogramIntervalUs = 1'000'000 / 8; break;
				case SettingsOscillogramSampleRate::hz16: oscillogramIntervalUs = 1'000'000 / 16; break;
				case SettingsOscillogramSampleRate::hz32: oscillogramIntervalUs = 1'000'000 / 32; break;
				default: oscillogramIntervalUs = 1'000'000 / 64; break;
			}

			if (esp_timer_get_time() >= _oscillogramTimeUs) {
				_oscillogramHistory[_oscillogramHistoryIndex] = oscillogramTemp;

				_oscillogramHistoryIndex++;

				if (_oscillogramHistoryIndex >= _oscillogramHistoryCapacity)
					_oscillogramHistoryIndex = 0;

				if (_oscillogramHistorySize < _oscillogramHistoryCapacity)
					_oscillogramHistorySize++;

				// Delaying
				_oscillogramTimeUs = esp_timer_get_time() + oscillogramIntervalUs;
			}

			// Computing min/max
			int16_t oscillogramMinTemp = std::numeric_limits<int16_t>::max();
			int16_t oscillogramMaxTemp = std::numeric_limits<int16_t>::min();

			for (size_t i = 0; i < _oscillogramHistorySize; i++) {
				oscillogramTemp = _oscillogramHistory[i];

				if (oscillogramTemp < oscillogramMinTemp)
					oscillogramMinTemp = oscillogramTemp;

				if (oscillogramTemp > oscillogramMaxTemp)
					oscillogramMaxTemp = oscillogramTemp;
			}

			// Drawing shit
			const int16_t oscillogramMaxMinDelta = oscillogramMaxTemp - oscillogramMinTemp;
			const int32_t oscillogramY = y2 - oscillogramHeight + 1;
			const int32_t oscillogramY2 = oscillogramY + oscillogramHeight - 1;

			// Chart
			{
				// renderer->strokeHorizontalLine(Point(bounds.getX(), oscillogramY), bounds.getWidth(), &Theme::bg1);

				int32_t oscillogramOldY = 0;
				int32_t oscillogramPointX = bounds.getX2();
				int32_t oscillogramPointY = oscillogramY2;

				const auto oscillogramTempToY = [oscillogramMinTemp, oscillogramMaxMinDelta, oscillogramY2](const int16_t temp) {
					return
						oscillogramMaxMinDelta == 0
						? oscillogramY2
						: oscillogramY2 - (temp - oscillogramMinTemp) * static_cast<int32_t>(oscillogramHeight - 1) / oscillogramMaxMinDelta;
				};

				// --
				// *
				int32_t oscillogramIndex;

				for (size_t i = 0; i < _oscillogramHistorySize; i++) {
					oscillogramIndex = static_cast<int32_t>(_oscillogramHistoryIndex) - 1 - i;

					if (oscillogramIndex < 0)
						oscillogramIndex = _oscillogramHistoryCapacity + oscillogramIndex;

					oscillogramTemp = _oscillogramHistory[oscillogramIndex];

					oscillogramPointY = oscillogramTempToY(oscillogramTemp);

					renderer->strokeVerticalLine(
						Point(oscillogramPointX, oscillogramPointY),
						oscillogramY2 - oscillogramPointY + 1,
						getPaletteColor(
							palette,
							minHistogramTemp,
							maxHistogramTemp,
							maxHistogramTemp - minHistogramTemp,
							isotherm,
							oscillogramTemp
						)
					);

					// Connecting old with new
					if (i > 0) {
						const auto oscillogramLineMinY = std::min(oscillogramPointY, oscillogramOldY);
						const auto oscillogramLineMaxY = std::max(oscillogramPointY, oscillogramOldY);

						renderer->strokeVerticalLine(
							Point(oscillogramPointX, oscillogramLineMinY),
							oscillogramLineMaxY - oscillogramLineMinY + 1,
							&Theme::fg1
						);
					}

					oscillogramOldY = oscillogramPointY;
					oscillogramPointX--;
				}
			}

			// Labels
			{
				constexpr static auto oscillogramChartLabelFont = &Theme::fontSmall;
				constexpr static uint8_t oscillogramChartLabelFontScale = 1;
				constexpr static uint8_t oscillogramChartLabelHorizontalTextMargin = 2;
				constexpr static uint8_t oscillogramChartLabelVerticalTextMargin = 1;

				const auto renderOscillogramLabel = [renderer](const Rectangle& labelBounds, const char* text) {
					renderer->fillRectangle(
						labelBounds,
						&Theme::bg1
					);

					renderer->putText(
						Point(
							labelBounds.getX() + oscillogramChartLabelHorizontalTextMargin,
							labelBounds.getY() + oscillogramChartLabelVerticalTextMargin
						),
						oscillogramChartLabelFont,
						oscillogramChartLabelFontScale,
						&Theme::fg1,
						text
					);
				};

				// Min
				oscillogramTemp = celsiusToSelectedUnit(oscillogramMinTemp);

				std::snprintf(
					text.data(),
					text.size(),
					"%d.%d / %" PRIu32 " s",
					oscillogramTemp / 10,
					oscillogramTemp % 10,
					oscillogramIntervalUs * bounds.getWidth() / 1'000'000
				);

				renderOscillogramLabel(
					Rectangle(
						bounds.getX(),
						y2 - oscillogramChartLabelFont->getLineHeight(oscillogramChartLabelFontScale) - oscillogramChartLabelVerticalTextMargin * 2 + 1,
						oscillogramChartLabelFont->getWidth(oscillogramChartLabelFontScale, text.data()) + oscillogramChartLabelHorizontalTextMargin * 2,
						oscillogramChartLabelFont->getLineHeight(oscillogramChartLabelFontScale) + oscillogramChartLabelVerticalTextMargin * 2
					),
					text.data()
				);

				// Max
				formatTemp(text, oscillogramMaxTemp);

				renderOscillogramLabel(
					Rectangle(
						bounds.getX(),
						oscillogramY,
						oscillogramChartLabelFont->getWidth(oscillogramChartLabelFontScale, text.data()) + oscillogramChartLabelHorizontalTextMargin * 2,
						oscillogramChartLabelFont->getLineHeight(oscillogramChartLabelFontScale) + oscillogramChartLabelVerticalTextMargin * 2
					),
					text.data()
				);
			}
		}

		// Rendering spots
		{
			// Bounds
			if (th.settings.spots.min || th.settings.spots.max) {
				const auto measurementBoundsLesserThanScreen =
					th.settings.measurementBounds.width < MLX90640::frameWidth
					|| th.settings.measurementBounds.height < MLX90640::frameHeight;

				const auto measurementBoundsMenuVisible = th.menu && th.menuRouter.getRoute() == MenuRoute::spotBounds;

				if (measurementBoundsLesserThanScreen || measurementBoundsMenuVisible) {
					const int32_t measurementBoundsScreenX = frameCoordToScreen(measurementBoundsFrameX);
					const int32_t measurementBoundsScreenY = frameCoordToScreen(measurementBoundsFrameY);
					const int32_t measurementBoundsScreenX2 = frameCoordToScreen(measurementBoundsFrameX2 + 1);
					const int32_t measurementBoundsScreenY2 = frameCoordToScreen(measurementBoundsFrameY2 + 1);
					const uint16_t measurementBoundsScreenWidth = measurementBoundsScreenX2 - measurementBoundsScreenX + 1;
					const uint16_t measurementBoundsScreenHeight = measurementBoundsScreenY2 - measurementBoundsScreenY + 1;

					if (measurementBoundsMenuVisible) {
						renderer->strokeRectangle(
							Rectangle(
								measurementBoundsScreenX,
								measurementBoundsScreenY,
								measurementBoundsScreenWidth,
								measurementBoundsScreenHeight
							),
							&Theme::fg6
						);
					}

					constexpr static uint8_t lineLength = 8;

					// Top left
					renderer->strokeHorizontalLine(Point(measurementBoundsScreenX, measurementBoundsScreenY), lineLength, &Theme::fg1);
					renderer->strokeVerticalLine(Point(measurementBoundsScreenX, measurementBoundsScreenY), lineLength, &Theme::fg1);

					// Top right
					renderer->strokeHorizontalLine(Point(measurementBoundsScreenX2 - lineLength + 1, measurementBoundsScreenY), lineLength, &Theme::fg1);
					renderer->strokeVerticalLine(Point(measurementBoundsScreenX2, measurementBoundsScreenY), lineLength, &Theme::fg1);

					// Bottom right
					renderer->strokeHorizontalLine(Point(measurementBoundsScreenX2 - lineLength + 1, measurementBoundsScreenY2), lineLength, &Theme::fg1);
					renderer->strokeVerticalLine(Point(measurementBoundsScreenX2, measurementBoundsScreenY2 - lineLength + 1), lineLength, &Theme::fg1);

					// Bottom left
					renderer->strokeHorizontalLine(Point(measurementBoundsScreenX, measurementBoundsScreenY2), lineLength, &Theme::fg1);
					renderer->strokeVerticalLine(Point(measurementBoundsScreenX, measurementBoundsScreenY2 - lineLength + 1), lineLength, &Theme::fg1);
				}
			}

			// Spots
			const auto renderSpot = [renderer, &text, x2, y2](const Spot& spot, const Color* textColor) {
				constexpr static uint8_t crossThickness = 2;
				constexpr static uint8_t crossLength = crossThickness * 4;

				const auto renderCross = [renderer](const Point& position, const Color* color) {
					renderer->fillRectangle(
						{
							position.getX() - crossLength / 2,
							position.getY() - crossThickness / 2,
							crossLength,
							crossThickness
						},
						color
					);

					renderer->fillRectangle(
						{
							position.getX() - crossThickness / 2,
							position.getY() - crossLength / 2,
							crossThickness,
							crossLength
						},
						color
					);
				};

				renderCross(spot.screenPosition + Point(_textShadowOffset, _textShadowOffset), &Theme::bg1);
				renderCross(spot.screenPosition, textColor);

				// Label
				constexpr static uint8_t labelMargin = 4;
				constexpr static uint8_t labelTextMarginVertical = 2;
				constexpr static uint8_t labelTextMarginHorizontal = 4;
				constexpr static uint8_t labelCornerRadius = 3;

				formatTemp(text, spot.temp);

				const auto labelTextSize = _labelFont->getSize(_labelFontScale, text.data());

				Rectangle labelBounds {};
				labelBounds.setWidth(static_cast<uint16_t>(labelTextSize.getWidth() + labelTextMarginHorizontal * 2));
				labelBounds.setHeight(_labelFont->getLineHeight(_labelFontScale) + labelTextMarginVertical * 2);

				labelBounds.setX(std::clamp<int32_t>(
					spot.screenPosition.getX() - labelBounds.getWidth() / 2,
					0,
					x2 - labelBounds.getWidth() + 1
				));

				labelBounds.setY(
					spot.screenPosition.getY() + crossLength + labelMargin + labelBounds.getHeight() - 1 >= y2
					? spot.screenPosition.getY() - crossLength - labelMargin - labelBounds.getHeight()
					: spot.screenPosition.getY() + crossLength + labelMargin
				);

				renderer->fillRectangle(
					labelBounds,
					labelCornerRadius,
					&Theme::bg1
				);

				// renderer->strokeRectangle(
				// 	labelBounds,
				// 	labelCornerRadius,
				// 	textColor
				// );

				renderer->putText(
					Point(
						labelBounds.getXCenter() - labelTextSize.getWidth() / 2 + 1,
						labelBounds.getYCenter() - labelTextSize.getHeight() / 2 + 1
					),
					_labelFont,
					_labelFontScale,
					textColor,
					text.data()
				);
			};

			if (th.settings.spots.min)
				renderSpot(_minSpot, &Theme::spotMin);

			if (th.settings.spots.max)
				renderSpot(_maxSpot, &Theme::spotMax);

			if (th.settings.spots.manual)
				renderSpot(_manualSpot, &Theme::spotManual);
		}

		// Rendering FPS
		if (th.settings.FPSIndicator) {
			std::snprintf(text.data(), text.size(), "%" PRIu8, th.FPS);

			renderer->putText(
				Point(10, 10),
				&Theme::fontSmall,
				5,
				&Theme::yellow,
				text.data()
			);
		}
	}

	int16_t ThermalView::celsiusToFahrenheit(const int16_t celsius) noexcept {
		return static_cast<int16_t>(static_cast<int32_t>(celsius) * 9 / 5 + 320);
	}

	int16_t ThermalView::celsiusToKelvin(const int16_t celsius) noexcept {
		return static_cast<int16_t>(static_cast<int32_t>(celsius) + 2731);
	}

	int16_t ThermalView::celsiusToSelectedUnit(const int16_t celsius) {
		switch (Thermaller::getInstance().settings.temperatureUnit) {
			case SettingsTemperatureUnit::celsius:
				return celsius;
			case SettingsTemperatureUnit::fahrenheit:
				return celsiusToFahrenheit(celsius);
			default:
				return celsiusToKelvin(celsius);
		}
	}

	void ThermalView::formatTemp(std::span<char> text, int16_t celsius) {
		celsius = celsiusToSelectedUnit(celsius);

		std::snprintf(
			text.data(),
			text.size(),
			"%d.%d",
			celsius / 10,
			std::abs(celsius) % 10
		);
	}

	int32_t ThermalView::frameCoordToScreen(const uint8_t framePos) {
		return framePos * _framePixelSize;
	}

	int32_t ThermalView::frameCoordToScreenCentered(const uint8_t framePos) {
		return frameCoordToScreen(framePos) + _framePixelSize / 2;
	}

	Point ThermalView::framePositionToScreenCentered(const uint8_t frameX, const uint8_t frameY) {
		return {
			frameCoordToScreenCentered(frameX),
			frameCoordToScreenCentered(frameY)
		};
	}

	int32_t ThermalView::getMeasurementBoundsYOffset() const {
		const auto& th = Thermaller::getInstance();

		int32_t result = 0;

		if (enableOscillogram && th.settings.oscillogram.visible)
			result -= 1;

		if (th.settings.histogram.visible)
			result -= 1;

		return result;
	}

	MLXThermalView::MLXThermalView() {
		frame = _frameCopy;
	}

	void MLXThermalView::onTick() {
		ThermalView::onTick();
	}

	void MLXThermalView::onEvent(Event* event) {
		ThermalView::onEvent(event);

		const auto joystickEvent = event->as<JoystickEvent>();

		if (!joystickEvent)
			return;

		auto& th = Thermaller::getInstance();

		if (joystickEvent->type == JoystickEventType::release) {
			_shutterTimeUs = esp_timer_get_time();
			th.audioPlayer.play(&Sounds::shutter);
			event->setHandled(true);

			// Saving frame
			const auto ptr = reinterpret_cast<const uint8_t*>(frame.data());
			GalleryFilesystem::write({ ptr, frame.size() * sizeof(int16_t) });
		}
		else if (joystickEvent->type == JoystickEventType::hold) {
			th.menuRouter.clear();
			th.menuRouter.push(MenuRoute::capture);
			th.fromMenuRoute();

			th.audioPlayer.play(&Sounds::feedback);
			event->setHandled(true);
		}
	}

	void MLXThermalView::onRender(Renderer* renderer, const Rectangle& bounds) {
		auto& th = Thermaller::getInstance();

		// Copying frame to prevent cross-core incest
		xSemaphoreTake(th.MLX.frameMutex, portMAX_DELAY);
		std::ranges::copy(th.MLX.frame, _frameCopy.begin());
		xSemaphoreGive(th.MLX.frameMutex);

		ThermalView::onRender(renderer, bounds);

		const auto& center = bounds.getCenter();
		const auto y2 = bounds.getY2();

		// Triggers
		if (th.settings.triggers.enabled && esp_timer_get_time() > _triggerCheckStartupDelayUs) {
			const int16_t triggerMinDelta = minFrameTemp - th.settings.triggers.min * 10;
			const int16_t triggerMaxDelta = maxFrameTemp - th.settings.triggers.max * 10;

			const auto triggerOvercooling = triggerMinDelta <= 0;
			const auto triggerOverheat = triggerMaxDelta >= 0;

			if (triggerOverheat || triggerOvercooling) {
				std::array<char, 24> labelText;

				if (triggerOverheat) {
					std::snprintf(
						labelText.data(),
						labelText.size(),
						"Overheat by %" PRIi16 ".%" PRIi16,
						triggerMaxDelta / 10,
						triggerMaxDelta % 10
					);
				}
				else {
					std::snprintf(
						labelText.data(),
						labelText.size(),
						"Overcooling by %" PRIi16 ".%" PRIi16,
						-triggerMinDelta / 10,
						-triggerMinDelta % 10
					);
				}

				constexpr static uint8_t labelTextMarginHorizontal = 6;
				constexpr static uint8_t labelTextMarginVertical = 2;

				const auto labelTextWidth = Theme::fontNormal.getWidth(labelText.data());

				const auto labelPosition = Rectangle(
					center.getX() - labelTextWidth / 2 - labelTextMarginHorizontal,
					40,
					labelTextWidth + labelTextMarginHorizontal * 2,
					Theme::fontNormal.getLineHeight() + labelTextMarginVertical * 2
				);

				renderer->fillRectangle(
					labelPosition,
					4,
					&Theme::bg1
				);

				renderer->putText(
					Point(
						labelPosition.getX() + labelTextMarginHorizontal,
						labelPosition.getY() + labelTextMarginVertical
					),
					&Theme::fontNormal,
					triggerOverheat ? &Theme::triggerMax : &Theme::triggerMin,
					labelText.data()
				);

				if (esp_timer_get_time() > _triggerTimeUs) {
					Thermaller::getInstance().audioPlayer.play(&Sounds::trigger);

					_triggerTimeUs = esp_timer_get_time() + TriggerSound::intervalUs;
				}
			}
			else {
				_triggerTimeUs = 0;
			}
		}

		// Shutter
		if (_shutterTimeUs > 0) {
			auto deltaTimeUs = esp_timer_get_time() - _shutterTimeUs;

			if (deltaTimeUs >= _shutterIntervalUs) {
				deltaTimeUs = _shutterIntervalUs;
				_shutterTimeUs = 0;
			}

			constexpr static auto shutterIntervalUsDiv2 = _shutterIntervalUs / 2;

			const uint16_t shutterSize =
				deltaTimeUs <= shutterIntervalUsDiv2
				? (bounds.getHeight() / 2) * deltaTimeUs / shutterIntervalUsDiv2
				: (bounds.getHeight() / 2) * (shutterIntervalUsDiv2 - (deltaTimeUs - shutterIntervalUsDiv2)) / shutterIntervalUsDiv2;

			// Upper
			renderer->fillRectangle(
				Rectangle(
					0,
					0,
					bounds.getWidth(),
					shutterSize
				),
				&Theme::bg1
			);

			// Lower
			renderer->fillRectangle(
				Rectangle(
					0,
					y2 - shutterSize,
					bounds.getWidth(),
					shutterSize
				),
				&Theme::bg1
			);
		}
	}

	GalleryThermalView::GalleryThermalView() {
		enableSpotsInterpolation = false;
		enableOscillogram = false;
	}

	void GalleryThermalView::onEvent(Event* event) {
		ThermalView::onEvent(event);
	}
}
