#include <ranges>
#include <span>
#include <array>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include <esp_timer.h>

#include "Thermaller.hpp"
#include "UI/ThermalView.hpp"
#include "UI/Theme.hpp"
#include "Resources/Sounds.hpp"
#include "Hardware/Joystick/Joystick.hpp"
#include "Settings/GalleryFilesystem.hpp"
#include "Settings/Settings.hpp"

namespace pizda {
	ThermalView::ThermalView() {
		_manualSpot.framePosition = {
			MLX90640::frameWidth / 2,
			MLX90640::frameHeight / 2
		};

		_manualSpot.updateScreenPositionDirectly();
	}

	void ThermalView::onTick() {
		interpolate();
		invalidate();
	}

	void ThermalView::onEvent(Event* event) {
		Control::onEvent(event);


	}

	void ThermalView::onRender(Renderer* renderer, const Rectangle& bounds) {
		auto& th = Thermaller::getInstance();

		// Keeping this shit for later use
		const auto x2 = bounds.getX2();
		const auto y2 = bounds.getY2();
		const auto& center = bounds.getCenter();

		std::array<char, 8> text;

		// Fetching latest MLX frame. Since rendering might take a while, it would be nice to copy it

		int16_t histogramMinTemp = 0;
		int16_t histogramMaxTemp = 0;

		int32_t histogramAvgTempSum = 0;
		size_t histogramAvgTempCount = 0;

		{
			int16_t histogramFrameMinTemp = std::numeric_limits<int16_t>::max();
			int16_t histogramFrameMaxTemp = std::numeric_limits<int16_t>::min();

			int16_t spotMinTemp = std::numeric_limits<int16_t>::max();
			int16_t spotMaxTemp = std::numeric_limits<int16_t>::min();

			int32_t spotMinX = 0;
			int32_t spotMinY = 0;

			int32_t spotMaxX = 0;
			int32_t spotMaxY = 0;

			uint8_t measurementBoundsX = MLX90640::frameWidth / 2 - th.settings.measurementBounds.horizontal / 2;
			uint8_t measurementBoundsY = MLX90640::frameHeight / 2 - th.settings.measurementBounds.vertical / 2;
			uint8_t measurementBoundsX2 = measurementBoundsX + th.settings.measurementBounds.horizontal - 1;
			uint8_t measurementBoundsY2 = measurementBoundsY + th.settings.measurementBounds.vertical - 1;

			size_t frameIndex = 0;
			int16_t frameTemp;

			float MLXTemp;

			// Copying measured temperatures
			if (copyFrameFromMLX)
				xSemaphoreTake(th.MLX.frameMutex, portMAX_DELAY);

			for (size_t frameY = 0; frameY < MLX90640::frameHeight; frameY++) {
				for (size_t frameX = 0; frameX < MLX90640::frameWidth; frameX++) {
					MLXTemp = th.MLX.frame[frameIndex];

					// NaN values is a common problem with MLX modules - it usually means that current pixel is broken
					// We will mark such pixels as shitty ones and replace with average values later
					if (std::isnan(MLXTemp)) {
						if (copyFrameFromMLX)
							frame[frameIndex] = _frameShittyTemp;
					}
					else {
						// Copying source float temperature and converting it to integer value with factor of 10
						// So 36.6 deg Celsius will become 366 deca... Celsius? Whatever
						if (copyFrameFromMLX) {
							frameTemp = static_cast<int16_t>(MLXTemp * 10.f);
							frame[frameIndex] = frameTemp;
						}
						else {
							frameTemp = frame[frameIndex];
						}

						// Computing histogram min / max / avg temperatures
						if (frameTemp < histogramFrameMinTemp)
							histogramFrameMinTemp = frameTemp;

						if (frameTemp > histogramFrameMaxTemp)
							histogramFrameMaxTemp = frameTemp;

						histogramAvgTempSum += frameTemp;
						histogramAvgTempCount++;

						// Computing spots min/max temperatures
						if (
							frameX >= measurementBoundsX
							&& frameY >= measurementBoundsY
							&& frameX <= measurementBoundsX2
							&& frameY <= measurementBoundsY2
						) {
							if (frameTemp < spotMinTemp) {
								spotMinX = frameX;
								spotMinY = frameY;
								spotMinTemp = frameTemp;
							}

							if (frameTemp > spotMaxTemp) {
								spotMaxX = frameX;
								spotMaxY = frameY;
								spotMaxTemp = frameTemp;
							}
						}
					}

					frameIndex++;
				}
			}

			if (copyFrameFromMLX)
				xSemaphoreGive(th.MLX.frameMutex);

			// Computing average temperature
			histogramAvgTempSum /= histogramAvgTempCount;

			// Replacing all shitty pixels with computed average value
			for (auto& i : frame) {
				if (i == _frameShittyTemp) {
					i = static_cast<int16_t>(histogramAvgTempSum);
				}
			}

			// Updating spots
			_minSpot.framePosition = Point(spotMinX, spotMinY);
			_maxSpot.framePosition = Point(spotMaxX, spotMaxY);

			// Applying histogram range
			if (th.settings.histogram.rangeAuto) {
				histogramMinTemp = histogramFrameMinTemp;
				histogramMaxTemp = histogramFrameMaxTemp;
			}
			else {
				histogramMinTemp = th.settings.histogram.rangeMin * 10;
				histogramMaxTemp = th.settings.histogram.rangeMax * 10;
			}
		}

		const auto hMaxMinDelta = histogramMaxTemp - histogramMinTemp;

		// Determining which palette to use
		const auto palette = th.settings.getPaletteSpan();

		const auto getTemperatureColor = [hMaxMinDelta, histogramMinTemp, histogramMaxTemp, palette, &th](int16_t t) -> const RGB565Color* {
			t = std::clamp(t, histogramMinTemp, histogramMaxTemp);

			if (t >= th.settings.isotherm * 10)
				return &Theme::isotherm;

			size_t paletteIndex;

			if (hMaxMinDelta == 0) {
				paletteIndex = 0;
			}
			else {
				paletteIndex = static_cast<uint16_t>((t - histogramMinTemp) * palette.size() / hMaxMinDelta);

				if (paletteIndex >= palette.size())
					paletteIndex = palette.size() - 1;
			}

			return &palette[paletteIndex];
		};

		// Rendering frame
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
					const int32_t screenX11 = x2 - frameY * _framePixelSize + 1;

				    for (uint8_t subPixelY = 0; subPixelY < _framePixelSize; ++subPixelY) {
				    	// Taking weights for current row
				        const auto weightYN = weightsN[subPixelY];
				        const auto weightYP = weightsP[subPixelY];

				        for (uint8_t frameX = 0; frameX < MLX90640::frameWidth; ++frameX) {
				        	const int32_t screenY11 = y2 - frameX * _framePixelSize + 1;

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
				            		Point(screenX11 - subPixelY, screenY11 - subPixelX),
				            		getTemperatureColor(interpolatedTemperature)
				            	);
				            }
				        }
				    }
				}
			}
			// Blazingly 🔥 fast 🚀 as diarrhea, HOLD THIS
			else {
				Rectangle pBounds { 0, 0, _framePixelSize, _framePixelSize};

				for (uint8_t frameY = 0; frameY < MLX90640::frameHeight; ++frameY) {
					pBounds.setX(x2 - _framePixelSize - frameY * _framePixelSize + 1);

					for (uint8_t frameX = 0; frameX < MLX90640::frameWidth; ++frameX) {
						pBounds.setY(y2 - _framePixelSize - frameX * _framePixelSize + 1);

						renderer->fillRectangle(
							pBounds,
							getTemperatureColor(frame[frameY * MLX90640::frameWidth + frameX])
						);
					}
				}
			}
		}

		// Rendering histogram & battery indicator
		{
			constexpr static uint8_t toolbarMargin = 8;
			constexpr static uint8_t toolbarGap = 10;

			constexpr static uint8_t histogramHeight = 10;
			constexpr static uint8_t histogramTextMargin = 5;

			constexpr static uint8_t batteryWidth = 22;
			constexpr static uint8_t batteryHeight = histogramHeight;
			constexpr static uint8_t batteryTipWidth = 2;
			constexpr static uint8_t batteryTipHeight = 4;
			constexpr static uint8_t batteryBodyThickness = 1;
			constexpr static uint16_t batteryMaxChargeWidth = batteryWidth - batteryTipWidth - batteryBodyThickness * 2;

			const int32_t histogramX = bounds.getX() + toolbarMargin;
			const int32_t histogramY = y2 - toolbarMargin - histogramHeight;
			const uint16_t histogramWidth = bounds.getWidth() - toolbarMargin - toolbarGap - batteryWidth - toolbarMargin;
			const uint16_t histogramActiveWidth = histogramWidth - 2;
			constexpr static uint16_t histogramActiveHeight = histogramHeight - 2;

			const int32_t batteryX = x2 - toolbarMargin - batteryWidth;
			const int32_t batteryY = histogramY;
			const int32_t batteryYCenter = batteryY + batteryHeight / 2;

			// Rendering histogram
			if (th.settings.histogram.visible) {
				renderer->strokeRectangle(
					Rectangle(histogramX, histogramY, histogramWidth, histogramHeight),
					&Theme::bg1
				);

				float histogramTemp = histogramMinTemp;
				const float histogramTempStep = static_cast<float>(hMaxMinDelta) / static_cast<float>(histogramActiveWidth);

				for (uint16_t i = 0; i < histogramActiveWidth; i++) {
					renderer->strokeVerticalLine(
						Point(histogramX + 1 + i, histogramY + 1),
						histogramActiveHeight,
						getTemperatureColor(histogramTemp)
					);

					histogramTemp += histogramTempStep;
				}

				// Texts
				const auto textY = histogramY - histogramTextMargin - _font->getLineHeight(_fontScale);

				// Left
				std::snprintf(text.data(), text.size(), "%.1f", celsiusToSelectedUnit(static_cast<float>(histogramMinTemp) / 10.f));

				renderShadowedText(
					renderer,
					{
						histogramX,
						textY
					},
					text.data()
				);

				// Right
				std::snprintf(text.data(), text.size(), "%.1f", celsiusToSelectedUnit(static_cast<float>(histogramMaxTemp) / 10.f));

				renderShadowedText(
					renderer,
					{
						histogramX + histogramWidth - _font->getWidth(_fontScale, text.data()),
						textY
					},
					text.data()
				);
			}

			// Rendering battery
			{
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
				const auto batteryChargeWidth = Math::divideRounding<uint32_t>(batteryCharge * batteryMaxChargeWidth, 0xFFFF);

				constexpr static std::array batteryChargeColorPairs {
					std::pair<const Color*, const Color*> { &Theme::batteryBad1, &Theme::batteryBad2 },
					std::pair<const Color*, const Color*> { &Theme::batteryNeutral1, &Theme::batteryNeutral2 },
					std::pair<const Color*, const Color*> { &Theme::green, &Theme::batteryGood1 }
				};

				const auto& batteryChargeColorPair = batteryChargeColorPairs[Math::divideRounding<uint32_t>(batteryCharge * (batteryChargeColorPairs.size() - 1), 0xFFFF)];

				renderer->fillRectangle(
					Rectangle(
						batteryX + batteryBodyThickness,
						batteryY + batteryBodyThickness,
						batteryChargeWidth,
						batteryHeight - batteryBodyThickness * 2
					),
					batteryChargeColorPair.first
				);

				renderer->fillRectangle(
					Rectangle(
						batteryX + batteryBodyThickness + batteryChargeWidth,
						batteryY + batteryBodyThickness,
						batteryMaxChargeWidth - batteryChargeWidth,
						batteryHeight - batteryBodyThickness * 2
					),
					batteryChargeColorPair.second
				);

				// Voltage
				const auto batteryVoltageMV = th.battery.getVoltageMV();

				std::snprintf(text.data(), text.size(), "%d.%dV", static_cast<uint16_t>(batteryVoltageMV / 1'000), static_cast<uint16_t>(batteryVoltageMV % 1'000 / 100));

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

		// Rendering spots
		{
			// Bounds
			if (th.settings.spots.min || th.settings.spots.max) {
				const uint16_t measurementBoundsWidth = th.settings.measurementBounds.vertical * _framePixelSize;
				const uint16_t measurementBoundsHeight = th.settings.measurementBounds.horizontal * _framePixelSize;
				const int32_t measurementBoundsX = center.getX() - measurementBoundsWidth / 2;
				const int32_t measurementBoundsY = center.getY() - measurementBoundsHeight / 2;
				const int32_t measurementBoundsX2 = measurementBoundsX + measurementBoundsWidth - 1;
				const int32_t measurementBoundsY2 = measurementBoundsY + measurementBoundsHeight - 1;

				if (th.menu && th.menu->getRoute() == MenuRoute::thermalMeasurementBounds) {
					renderer->strokeRectangle(
						Rectangle(measurementBoundsX, measurementBoundsY, measurementBoundsWidth, measurementBoundsHeight),
						&Theme::fg6
					);
				}

				constexpr static uint8_t lineLength = 8;

				// Top left
				renderer->strokeHorizontalLine(Point(measurementBoundsX, measurementBoundsY), lineLength, &Theme::fg1);
				renderer->strokeVerticalLine(Point(measurementBoundsX, measurementBoundsY), lineLength, &Theme::fg1);

				// Top right
				renderer->strokeHorizontalLine(Point(measurementBoundsX2 - lineLength + 1, measurementBoundsY), lineLength, &Theme::fg1);
				renderer->strokeVerticalLine(Point(measurementBoundsX2, measurementBoundsY), lineLength, &Theme::fg1);

				// Bottom right
				renderer->strokeHorizontalLine(Point(measurementBoundsX2 - lineLength + 1, measurementBoundsY2), lineLength, &Theme::fg1);
				renderer->strokeVerticalLine(Point(measurementBoundsX2, measurementBoundsY2 - lineLength + 1), lineLength, &Theme::fg1);

				// Bottom left
				renderer->strokeHorizontalLine(Point(measurementBoundsX, measurementBoundsY2), lineLength, &Theme::fg1);
				renderer->strokeVerticalLine(Point(measurementBoundsX, measurementBoundsY2 - lineLength + 1), lineLength, &Theme::fg1);
			}

			// Spots
			const auto renderSpot = [renderer, &text, this](const Spot& spot, const Color* textColor) {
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
				constexpr static uint8_t labelTextMarginHorizontal = 5;
				constexpr static uint8_t labelCornerRadius = 0;

				const auto frameTemperatureC =
					static_cast<float>(frame[spot.framePosition.getY() * MLX90640::frameWidth + spot.framePosition.getX()])
					/ 10.f;

				std::snprintf(
					text.data(),
					text.size(),
					"%.1f",
					celsiusToSelectedUnit(frameTemperatureC)
				);

				const auto labelTextSize = _font->getSize(_fontScale, text.data());
				const auto labelWidth = static_cast<uint16_t>(labelTextSize.getWidth() + labelTextMarginHorizontal * 2);

				const auto labelBounds = Rectangle(
					spot.screenPosition.getX() - labelWidth / 2,
					spot.screenPosition.getY() + crossLength + labelMargin,
					labelWidth,
					_font->getLineHeight(_fontScale) + labelTextMarginVertical * 2
				);

				renderer->fillRectangle(
					labelBounds,
					labelCornerRadius,
					&Theme::bg1
				);

				renderer->strokeRectangle(
					labelBounds,
					labelCornerRadius,
					textColor
				);

				renderer->putText(
					Point(
						labelBounds.getXCenter() - labelTextSize.getWidth() / 2 + 1,
						labelBounds.getYCenter() - labelTextSize.getHeight() / 2 + 1
					),
					_font,
					_fontScale,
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
		// std::snprintf(text.data(), text.size(), "%d", th.FPS);
		//
		// renderer->putText(
		// 	Point(10, 10),
		// 	&Theme::fontSmall,
		// 	5,
		// 	&Theme::yellow,
		// 	text.data()
		// );

		// Shutter
		if (_shutterTimeUs > 0) {
			auto deltaTimeUs = esp_timer_get_time() - _shutterTimeUs;

			if (deltaTimeUs >= _shutterIntervalUs) {
				deltaTimeUs = _shutterIntervalUs;
				_shutterTimeUs = 0;
			}

			constexpr static auto shutterIntervalUsDiv2 = _shutterIntervalUs / 2;

			uint16_t shutterSize =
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

	int32_t ThermalView::frameXToScreen(const uint8_t frameX) {
		return Config::Display::resolution.getWidth() - _framePixelSize / 2 - frameX * _framePixelSize;
	}

	int32_t ThermalView::frameYToScreen(const uint8_t frameY) {
		return Config::Display::resolution.getHeight() - _framePixelSize / 2 - frameY * _framePixelSize;
	}

	Point ThermalView::framePointToScreen(const Point& framePosition) {
		return {
			frameXToScreen(framePosition.getY()),
			frameYToScreen(framePosition.getX())
		};
	}

	float ThermalView::celsiusToFahrenheit(const float celsius) noexcept {
		return (celsius * static_cast<float>(9) / static_cast<float>(5)) + static_cast<float>(32);
	}

	float ThermalView::celsiusToKelvin(const float celsius) noexcept {
		return celsius + static_cast<float>(273.15);
	}

	float ThermalView::celsiusToSelectedUnit(const float celsius) {
		switch (Thermaller::getInstance().settings.temperatureUnit) {
			case SettingsTemperatureUnit::celsius:
				return celsius;
			case SettingsTemperatureUnit::fahrenheit:
				return celsiusToFahrenheit(celsius);
			default:
				return celsiusToKelvin(celsius);
		}
	}

	void ThermalView::renderShadowedText(Renderer* renderer, const Point& position, const uint8_t fontScale, const Color* textColor, const Color* shadowColor, const std::string_view text) {
		// Shadow
		renderer->putText(
			position + Point(_textShadowOffset, _textShadowOffset),
			_font,
			fontScale,
			shadowColor,
			text
		);

		// Text
		renderer->putText(
			position,
			_font,
			fontScale,
			textColor,
			text
		);
	}

	void ThermalView::renderShadowedText(Renderer* renderer, const Point& position, const std::string_view text) {
		renderShadowedText(renderer, position, _fontScale, &Theme::fg1, &Theme::bg1, text);
	}

	void ThermalView::interpolate() {
		if (enableSpotsInterpolation) {
			const auto delaTimeUs = esp_timer_get_time() - _interpolationTimeUs;

			const auto factor = EMAFilter::getDeltaTimeUsFactor(0.9f, delaTimeUs);
			_minSpot.interpolateScreenPosition(factor);
			_maxSpot.interpolateScreenPosition(factor);

			_interpolationTimeUs = esp_timer_get_time();
		}
		else {
			_minSpot.updateScreenPositionDirectly();
			_maxSpot.updateScreenPositionDirectly();
		}

	}

	MLXThermalView::MLXThermalView() {
		frame = _frameCopy;
	}

	void MLXThermalView::onEvent(Event* event) {
		ThermalView::onEvent(event);

		const auto joystickEvent = event->as<JoystickEvent>();

		if (!joystickEvent)
			return;

		auto& th = Thermaller::getInstance();

		const auto setManualSpot = [this](const Point& point) {
			_manualSpot.framePosition = {
				std::clamp<int32_t>(point.getX(), 0, MLX90640::frameWidth - 1),
				std::clamp<int32_t>(point.getY(), 0, MLX90640::frameHeight - 1)
			};

			_manualSpot.updateScreenPositionDirectly();
		};

		if (joystickEvent->type == JoystickEventType::release) {
			_shutterTimeUs = esp_timer_get_time();
			th.audioPlayer.play(&Sounds::shutter);

			const auto ptr = reinterpret_cast<const uint8_t*>(_frameCopy.data());
			GalleryFilesystem::write({ ptr, _frameCopy.size() * sizeof(int16_t) });

			event->setHandled(true);
		}
		else if (joystickEvent->type == JoystickEventType::hold) {
			th.setMenuRoute(MenuRoute::thermal);

			th.audioPlayer.play(&Sounds::feedback);
			event->setHandled(true);
		}
		else {
			if (th.settings.spots.manual) {
				if (joystickEvent->type == JoystickEventType::up) {
					setManualSpot({
						_manualSpot.framePosition.getX() + 1,
						_manualSpot.framePosition.getY()
					});
				}
				else if (joystickEvent->type == JoystickEventType::down) {
					setManualSpot({
						_manualSpot.framePosition.getX() - 1,
						_manualSpot.framePosition.getY()
					});
				}
				else if (joystickEvent->type == JoystickEventType::left) {
					setManualSpot({
						_manualSpot.framePosition.getX(),
						_manualSpot.framePosition.getY() + 1
					});
				}
				else if (joystickEvent->type == JoystickEventType::right) {
					setManualSpot({
						_manualSpot.framePosition.getX(),
						_manualSpot.framePosition.getY() - 1
					});
				}

				th.audioPlayer.play(&Sounds::feedback);
				event->setHandled(true);
			}
		}
	}

	void MLXThermalView::onRender(Renderer* renderer, const Rectangle& bounds) {
		ThermalView::onRender(renderer, bounds);
	}

	GalleryThermalView::GalleryThermalView() {
		copyFrameFromMLX = false;
		enableSpotsInterpolation = false;
	}

	void GalleryThermalView::onEvent(Event* event) {
		ThermalView::onEvent(event);
	}
}
