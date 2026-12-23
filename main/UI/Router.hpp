#pragma once

#include <cstdint>
#include <array>
#include <concepts>
#include <span>
#include <optional>
#include <functional>
#include <esp_log.h>

namespace pizda {
	template<typename TRoute, size_t historyCapacity>
	requires std::is_enum_v<TRoute>
	class Router {
		public:
			std::span<const TRoute> getHistory() const {
				return { _history + _index, _historySize };
			}

			size_t getHistorySize() const {
				return _historySize;
			}

			bool isEmpty() const {
				return _historySize == 0;
			}

			size_t getIndex() const {
				return _index;
			}

			bool setIndex(const size_t index) {
				if (index < 0 || index >= static_cast<int32_t>(_historySize) - 1)
					return false;

				const auto from = getRoute();

				_index = index;
				_historySize = _index + 1;

				const auto to = getRoute();

				if (from != to)
					_onRouteChanged(from, to);

				return true;
			}

			std::optional<TRoute> getRoute() {
				return _index >= 0 ? std::optional<TRoute>(_history[_index]) : std::nullopt;
			}

			void setRoute(TRoute route) {
				const auto from = getRoute();

				_history[_index] = route;

				const auto to = getRoute();

				if (from != to)
					_onRouteChanged(from, to);
			}

			bool push(TRoute route) {
				if (_index >= static_cast<int32_t>(historyCapacity) - 1)
					return false;

				const auto from = getRoute();

				_index++;
				_historySize++;
				_history[_index] = route;

				if (_onRouteChanged)
					_onRouteChanged(from, getRoute());

				return true;
			}

			bool back() {
				if (_index <= 0)
					return false;

				const auto from = getRoute();

				_index--;
				_historySize--;

				if (_onRouteChanged)
					_onRouteChanged(from, getRoute());

				return true;
			}

			void clear() {
				_index = -1;
				_historySize = 0;
			}

			void setOnRouteChanged(std::function<void(std::optional<TRoute> from, std::optional<TRoute> to)> callback) {
				_onRouteChanged = callback;
			}

		private:
			int32_t _index = -1;
			size_t _historySize = 0;
			TRoute _history[historyCapacity] {};

			std::function<void(std::optional<TRoute> from, std::optional<TRoute> to)> _onRouteChanged = nullptr;
	};
}