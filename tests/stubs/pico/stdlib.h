#pragma once

// Stand-in for the Pico SDK: the 4x3 keypad as key_matrix.h sees it through the GPIO calls.

#include <stdint.h>

#include <set>
#include <utility>

typedef unsigned int uint;

namespace fake_keypad
{
	// Pressed keys as (row pin, column pin).
	inline std::set<std::pair<uint, uint>> pressed;
	inline std::set<uint> high_pins;
}

inline void sleep_us(uint64_t) {}
