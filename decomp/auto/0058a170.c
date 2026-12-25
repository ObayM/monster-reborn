#include "../decomp.h"

/* tests an object's flag word and, if it matches, queries a packed value and dispatches a message; 16-bit return is 0 */
GAME_FN(0x58a170, CDECLCALL, uint16_t, sub_58a170, (uint8_t *p)) {
    uint16_t flags = FIELD(uint16_t, p, 4);
    if ((flags & 4) == 0 && (flags & 0xe000) == 0x4000) {
        uint32_t value = ((uint32_t)FIELD(uint16_t, p, 8) << 16) | (uint32_t)FIELD(uint16_t, p, 6);
        uint32_t b2 = FIELD(uint8_t, p, 2) & 1;
        if (CALL(Grave_ToOpponentsHand, (uint32_t)p, 1 - b2, (uint32_t)&value) != 0) {
            uint32_t v = value;
            uint32_t t = ((((v >> 24) & 0x7f) << 1) + ((v >> 12) & 1)) & 0xff;
            uint32_t c = (t << 8) | 3;
            uint32_t b = (uint32_t)FIELD(uint16_t, p, 0);
            uint32_t a = FIELD(uint8_t, p, 2) & 1;
            CALL(Player_AddMark, a, b, c);
        }
    }
    return 0;
}
