#include "UI/Menu/MenuItem.hpp"

#include <span>
#include <functional>
#include <inttypes.h>

#include "Resources/Sounds.hpp"

#include <YOBA/Core.hpp>
#include <YOBA/UI.hpp>

#include "UI/Menu/MenuRoute.hpp"
#include "UI/Theme.hpp"
#include "Hardware/Joystick/Joystick.hpp"

#include "Thermaller.hpp"
#include "Resources/Images.hpp"

namespace pizda {
	MenuItem::MenuItem() {
		setHeight(26);
		setTextColor(&Theme::fg4);
		_icon = &Images::menuIconPalette;
	}

	void MenuItem::onJoystickEvent(JoystickEvent* event) {

	}

	void MenuItem::setIcon(const Image* value) {
		_icon = value;
	}

	void MenuItem::onRender(Renderer* renderer, const Rectangle& bounds) {
		if (isActive())
			renderer->fillRectangle(bounds, &Theme::fg1);

		renderIcon(renderer, bounds);

		const auto textColor = isActive() ? &Theme::bg1 : getTextColor();

		renderer->putText(
			Point(
				bounds.getX() + paddingLeft + _icon->getSize().getWidth() + textOffsetFromImage,
				bounds.getYCenter() - Theme::fontNormal.getLineHeight() / 2
			),
			&Theme::fontNormal,
			textColor,
			getText()
		);
	}

	void MenuItem::renderIcon(Renderer* renderer, const Rectangle& bounds) const {
		renderer->putImage(
			Rectangle(bounds.getX() + paddingLeft,
				bounds.getYCenter() - _icon->getSize().getHeight() / 2,
				bounds.getWidth(),
				bounds.getHeight()
			),
			_icon
		);
	}

	void MenuItem::renderRightText(Renderer* renderer, const Rectangle& bounds, const uint8_t additionalMarginRight, const char* text) const {
		renderer->putText(
			Point(
				bounds.getX2() - paddingRight - additionalMarginRight - Theme::fontNormal.getWidth(text),
				bounds.getYCenter() - Theme::fontNormal.getLineHeight() / 2
			),
			&Theme::fontNormal,
			isActive() ? &Theme::bg1 : &Theme::fg7,
			text
		);
	}

	void MenuItem::renderRightTextWithArrows(Renderer* renderer, const Rectangle& bounds, const char* text, const bool leftEnabled, const bool rightEnabled) const {
		constexpr static uint8_t triangleWidth = 4;
		constexpr static uint8_t triangleHeight = 7;
		constexpr static uint8_t triangleMargin = 8;

		if (isActive()) {
			int32_t x = bounds.getX2() - paddingRight;
			const auto yCenter = bounds.getYCenter();

			// Right triangle
			renderer->fillTriangle(
				Point(x, yCenter),
				Point(x - triangleWidth, yCenter - triangleHeight / 2),
				Point(x - triangleWidth, yCenter + triangleHeight / 2),
				rightEnabled ? &Theme::bg1 : &Theme::fg2
			);

			x -= triangleWidth + triangleMargin;

			// Text
			const auto textWidth = Theme::fontNormal.getWidth(text);

			renderer->putText(
				Point(
					x - textWidth,
					yCenter - Theme::fontNormal.getLineHeight() / 2
				),
				&Theme::fontNormal,
				&Theme::bg1,
				text
			);

			x -= textWidth + triangleMargin;

			// Left triangle
			renderer->fillTriangle(
				Point(x - triangleWidth, yCenter),
				Point(x, yCenter - triangleHeight / 2),
				Point(x, yCenter + triangleHeight / 2),
				leftEnabled ? &Theme::bg1 : &Theme::fg2
			);
		}
		else {
			renderRightText(renderer, bounds, 0, text);
		}
	}

	void MenuItem::renderRightCircle(Renderer* renderer, const Rectangle& bounds, const Color* color) const {
		renderer->fillCircle(
			Point(bounds.getX2() - paddingRight - rightCircleRadius, bounds.getYCenter()),
			rightCircleRadius,
			isActive() ? &Theme::bg1 : color
		);
	}

	RouteMenuItem::RouteMenuItem(const Image* icon, const std::string_view text, const Route route): _route(route) {
		setIcon(icon);
		setText(text);
	}

	Route RouteMenuItem::getRoute() const {
		return _route;
	}

	void RouteMenuItem::onJoystickEvent(JoystickEvent* event) {
		if (event->type != JoystickEventType::release)
			return;

		Application::getCurrent()->invokeLater([this] {
			auto& th = Thermaller::getInstance();
			th.setRoute(_route);

			th.menuRouter.clear();
			th.fromMenuRoute();

			th.audioPlayer.play(&Sounds::feedback);
		});
	}

	MenuRouteMenuItem::MenuRouteMenuItem(const std::string_view text, const MenuRoute route) : _route(route) {
		setText(text);
	}

	MenuRouteMenuItem::MenuRouteMenuItem(const Image* icon, const std::string_view text, const MenuRoute route) : MenuRouteMenuItem(text, route) {
		setIcon(icon);
	}

	MenuRoute MenuRouteMenuItem::getRoute() const {
		return _route;
	}

	void MenuRouteMenuItem::onJoystickEvent(JoystickEvent* event) {
		if (event->type != JoystickEventType::release)
			return;

		Application::getCurrent()->invokeLater([this] {
			auto& th = Thermaller::getInstance();

			th.menuRouter.push(_route);
			th.fromMenuRoute();

			th.audioPlayer.play(&Sounds::feedback);
		});
	}

	BackMenuItem::BackMenuItem() {
		setIcon(&Images::menuIconBack);
		setText("Back");
	}

	void BackMenuItem::onJoystickEvent(JoystickEvent* event) {
		if (event->type != JoystickEventType::release)
			return;

		Application::getCurrent()->invokeLater([] {
			auto& th = Thermaller::getInstance();

			th.menuRouter.back();
			th.fromMenuRoute();

			th.audioPlayer.play(&Sounds::feedback);
		});
	}

	CloseMenuItem::CloseMenuItem() {
		setIcon(&Images::menuIconBack);
		setText("Close");
	}

	void CloseMenuItem::onJoystickEvent(JoystickEvent* event) {
		if (event->type != JoystickEventType::release)
			return;

		Application::getCurrent()->invokeLater([] {
			auto& th = Thermaller::getInstance();

			th.menuRouter.clear();
			th.fromMenuRoute();

			th.audioPlayer.play(&Sounds::feedback);
		});
	}

	int32_t IntMenuItem::getMin() const {
		return _min;
	}

	void IntMenuItem::setMin(const int32_t min) {
		_min = min;

		invalidate();
	}

	int32_t IntMenuItem::getMax() const {
		return _max;
	}

	void IntMenuItem::setMax(const int32_t max) {
		_max = max;

		invalidate();
	}

	int32_t IntMenuItem::getSmallStep() const {
		return _smallStep;
	}

	void IntMenuItem::setSmallStep(const int32_t step) {
		_smallStep = step;

		invalidate();
	}

	int32_t IntMenuItem::getBigStep() const {
		return _bigStep;
	}

	void IntMenuItem::setBigStep(const int32_t step) {
		_bigStep = step;

		invalidate();
	}

	int32_t IntMenuItem::getValue() const {
		return _value;
	}

	void IntMenuItem::setValue(const int32_t value) {
		_value = value;

		invalidate();
	}

	void CallbackMenuItem::setCallback(const std::function<void()>& callback) {
		_callback = callback;
	}

	void CallbackMenuItem::onJoystickEvent(JoystickEvent* event) {
		MenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::release)
			return;

		if (!_callback)
			return;

		_callback();

		Thermaller::getInstance().audioPlayer.play(&Sounds::feedback);
	}

	void IntMenuItem::onJoystickEvent(JoystickEvent* event) {
		MenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		const auto step = event->razyob ? _bigStep : _smallStep;

		setValue(std::clamp(_value + (event->type == JoystickEventType::right ? step : -step), _min, _max));

		Thermaller::getInstance().audioPlayer.play(&Sounds::feedback);
	}

	void IntMenuItem::onRender(Renderer* renderer, const Rectangle& bounds) {
		MenuItem::onRender(renderer, bounds);

		char text[16] {};
		std::snprintf(text, 16, "%" PRId32, _value);

		renderRightTextWithArrows(
			renderer,
			bounds,
			text,
			_value > _min,
			_value < _max
		);
	}

	int32_t VariantMenuItem::getVariantIndex() const {
		return _variantIndex;
	}

	void VariantMenuItem::setVariantIndex(const uint8_t value) {
		_variantIndex = value;

		invalidate();
	}

	int32_t VariantMenuItem::getVariantCount() const {
		return _variantIndex;
	}

	void VariantMenuItem::setVariantCount(const uint8_t value) {
		_variantCount = value;

		invalidate();
	}

	void VariantMenuItem::onJoystickEvent(JoystickEvent* event) {
		MenuItem::onJoystickEvent(event);

		if (event->type != JoystickEventType::left && event->type != JoystickEventType::right)
			return;

		setVariantIndex(std::clamp(_variantIndex + (event->type == JoystickEventType::right ? 1 : -1), 0, _variantCount - 1));

		Thermaller::getInstance().audioPlayer.play(&Sounds::feedback);
	}

	void VariantMenuItem::onRender(Renderer* renderer, const Rectangle& bounds) {
		MenuItem::onRender(renderer, bounds);

		renderRightTextWithArrows(
			renderer,
			bounds,
			variantToString(),
			_variantIndex > 0,
			_variantIndex < _variantCount - 1
		);
	}

	void BoolMenuItem::onJoystickEvent(JoystickEvent* event) {
		if (event->type != JoystickEventType::release)
			return;

		_value = !_value;

		invalidate();

		Thermaller::getInstance().audioPlayer.play(&Sounds::feedback);
	}

	bool BoolMenuItem::getValue() const {
		return _value;
	}

	void BoolMenuItem::setValue(const bool value) {
		_value = value;
	}

	void BoolMenuItem::onRender(Renderer* renderer, const Rectangle& bounds) {
		MenuItem::onRender(renderer, bounds);

		if (!_value)
			return;

		renderRightCircle(renderer, bounds, &Theme::green);
	}
}
