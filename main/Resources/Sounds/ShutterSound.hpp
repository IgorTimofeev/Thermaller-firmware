#pragma once

#include <array>

#include <Sound.hpp>

namespace pizda {
	using namespace YOBA;

	class ShutterSound : public Sound {
		public:
			constexpr ShutterSound() : Sound(playables) {

			}
			
		private:
			constexpr static Note  p0 = { 3000, 20'000 };
			constexpr static Delay p1 = { 50'000 };
			constexpr static Note  p2 = { 3000, 20'000 };
			
			constexpr static std::array<const Playable*, 3> playables {
				&p0,
				&p1,
				&p2
			};
	};
}