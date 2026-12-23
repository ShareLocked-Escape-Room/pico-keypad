#ifndef KEY_REPORT_H
#define KEY_REPORT_H

#include <stdint.h>
#include <string.h>

// Decides when the host needs a new report: whenever the set of pressed keys differs from the
// one it was last told about. A key pressed before the previous one is released counts too.
class KeyReport
{
private:
	uint8_t sent[6] = {0};

public:
	// key_codes is what KeyMatrix::update() found. send(key_codes) returns whether the report
	// was handed over; if not, the next call tries again.
	template <typename Send>
	void update(const uint8_t (&key_codes)[6], Send send)
	{
		// Three keys in the corners of a rectangle make the fourth corner look pressed too.
		if (key_codes[3] != 0)
		{
			return;
		}

		if (memcmp(key_codes, sent, sizeof(sent)) != 0 && send(key_codes))
		{
			memcpy(sent, key_codes, sizeof(sent));
		}
	}
};

#endif // KEY_REPORT_H
