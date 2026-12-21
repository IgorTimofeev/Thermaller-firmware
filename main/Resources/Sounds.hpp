#pragma once

#include "Resources/Sounds/BootSound.hpp"
#include "Resources/Sounds/FeedbackSound.hpp"
#include "Resources/Sounds/ShutterSound.hpp"

namespace pizda {
	class Sounds {
		public:
			constexpr static BootSound boot {};
			constexpr static FeedbackSound feedback {};
			constexpr static ShutterSound shutter {};
	};
}