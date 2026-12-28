#pragma once

#include <Sound.hpp>

namespace pizda {
	using namespace YOBA;

	class BootSound : public Sound {
		public:
			constexpr BootSound() : Sound(playables) {

			}

		private:
			constexpr static Note  p0 = { 7500, 50'000 };
			constexpr static Delay p1 = { 50'000 };
			constexpr static Note  p2 = { 7500, 50'000 };

			constexpr static std::array<const Playable*, 3> playables {
				&p0,
				&p1,
				&p2
			};
	};

	class FeedbackSound : public Sound {
		public:
			constexpr FeedbackSound() : Sound(playables) {

			}

		private:
			constexpr static Note p0 = { 8'000, 20'000 };

			constexpr static std::array<const Playable*, 1> playables {
				&p0
			};
	};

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

	class TriggerSound : public Sound {
		public:
			constexpr TriggerSound() : Sound(playables) {

			}

			constexpr static uint32_t intervalUs = 250'000;

		private:
			constexpr static Note  p0 = { 3000, 20'000 };

			constexpr static std::array<const Playable*, 1> playables {
				&p0,
			};
	};

	class Sounds {
		public:
			constexpr static BootSound boot {};
			constexpr static FeedbackSound feedback {};
			constexpr static ShutterSound shutter {};
			constexpr static TriggerSound trigger {};
	};
}