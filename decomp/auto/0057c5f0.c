#include "../decomp.h"

/* Checks card location bits and posts an event when the position matches */
GAME_FN(0x57c5f0, CDECLCALL, uint32_t, sub_57c5f0_57c5f0, (uint8_t *card)) {
    uint32_t location;
    uint32_t word;
    uint32_t index;
    uint32_t expected;

    if ((*(uint16_t *)(card + 2) & 0x3000) == 0x2000)
        return 1;

    location = CALL_CDECL(0x5687d0, (uint32_t)*(uint8_t *)(card + 0x10));

    word = *(uint16_t *)(card + 2);
    if ((word & 1) != (location & 0xff))
        return 1;

    index = (word >> 1) & 0x1f;
    expected = (location >> 8) & 0xff;
    if (index != expected)
        return 1;

    CALL_CDECL(0x5b9170, (word << 15) | 0x94, index, 0, location >> 16);
    return 1;
}
