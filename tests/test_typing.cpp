// Types on a simulated keypad and checks which characters a host reads from the reports.

#include <algorithm>
#include <cstdio>
#include <string>

#include "key_matrix.h"
#include "key_report.h"

static int failures = 0;

static void check(const std::string &what, const std::string &got, const std::string &want)
{
	if (got != want)
	{
		std::printf("FAIL %s: got '%s', expected '%s'\n", what.c_str(), got.c_str(), want.c_str());
		++failures;
	}
}

class Bench
{
private:
	KeyMatrix matrix;
	KeyReport report;
	uint8_t host_keys[6] = {0};

	static std::pair<uint, uint> pins(char key)
	{
		static const std::string layout = "123456789E0\n";
		static const uint rows[] = {12, 11, 10, 9};
		static const uint cols[] = {15, 14, 13};
		const size_t index = layout.find(key);
		return {rows[index / 3], cols[index % 3]};
	}

	// A host enters each key that was not in the previous report.
	bool receive(const uint8_t (&key_codes)[6])
	{
		if (!host_ready)
		{
			return false;
		}
		for (uint8_t code : key_codes)
		{
			if (code && std::find(host_keys, host_keys + 6, code) == host_keys + 6)
			{
				typed += code == HID_KEY_0 ? '0' : code == HID_KEY_ENTER ? '\n' : char('1' + code - HID_KEY_1);
			}
		}
		std::copy(key_codes, key_codes + 6, host_keys);
		++reports;
		return true;
	}

public:
	bool host_ready = true;
	int reports = 0;
	std::string typed;

	Bench() { fake_keypad::pressed.clear(); }

	void press(char key) { fake_keypad::pressed.insert(pins(key)); }
	void release(char key) { fake_keypad::pressed.erase(pins(key)); }

	// One scan is 10 ms.
	void scan(int count)
	{
		for (int i = 0; i < count; ++i)
		{
			matrix.update();
			report.update(matrix.key_codes, [this](const uint8_t(&key_codes)[6])
						  { return receive(key_codes); });
		}
	}
};

int main()
{
	{
		Bench bench;
		for (char key : std::string("1470\n"))
		{
			bench.press(key);
			bench.scan(8);
			bench.release(key);
			bench.scan(8);
		}
		check("one key after another", bench.typed, "1470\n");
		check("a report per press and release", std::to_string(bench.reports), "10");
	}

	{
		Bench bench;
		const std::string code = "147258";
		for (size_t i = 0; i < code.size(); ++i)
		{
			bench.press(code[i]);
			bench.scan(3);
			if (i > 0)
			{
				bench.release(code[i - 1]);
			}
			bench.scan(5);
		}
		bench.release(code.back());
		bench.scan(5);
		check("next key pressed before the last is released", bench.typed, code);
	}

	{
		Bench bench;
		bench.press('5');
		bench.scan(200);
		check("a held key is typed once", bench.typed, "5");
		check("a held key is reported once", std::to_string(bench.reports), "1");
	}

	{
		Bench bench;
		bench.host_ready = false;
		bench.press('5');
		bench.scan(3);
		bench.host_ready = true;
		bench.scan(3);
		check("a key pressed while the host was busy", bench.typed, "5");
		bench.host_ready = false;
		bench.release('5');
		bench.scan(3);
		bench.host_ready = true;
		bench.scan(3);
		check("the release is reported too", std::to_string(bench.reports), "2");
	}

	{
		// 1, 3 and 7 are down and the matrix also shows 9.
		Bench bench;
		for (char key : std::string("1379"))
		{
			bench.press(key);
		}
		bench.scan(3);
		check("a phantom key is not typed", bench.typed, "");
	}

	std::printf(failures ? "%d checks failed\n" : "ok\n", failures);
	return failures ? 1 : 0;
}
