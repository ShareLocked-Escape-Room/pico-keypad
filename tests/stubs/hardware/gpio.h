#pragma once

#include "pico/stdlib.h"

enum
{
	GPIO_IN = 0,
	GPIO_OUT = 1
};

inline void gpio_init(uint) {}
inline void gpio_set_dir(uint, bool) {}
inline void gpio_pull_down(uint) {}

inline void gpio_put(uint pin, bool value)
{
	if (value)
	{
		fake_keypad::high_pins.insert(pin);
	}
	else
	{
		fake_keypad::high_pins.erase(pin);
	}
}

inline bool gpio_get(uint pin)
{
	for (const auto &key : fake_keypad::pressed)
	{
		if (key.second == pin && fake_keypad::high_pins.count(key.first))
		{
			return true;
		}
	}
	return false;
}
