#include "../decomp.h"

/* builds a packed 20-byte record from three packed args, returns 0 if the table flag at Place_State blocks it, else calls Card_TryPlay on it */
GAME_FN(0x57ee80, CDECLCALL, uint32_t, sub_57ee80, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint16_t s[10];
    uint16_t v;
    uint32_t idx, bit;

    s[3] = 0;
    s[4] = 0;
    s[5] = 0;
    s[6] = 0;
    s[7] = 0;
    s[0] = (uint16_t)p1;
    v = (uint16_t)(((((((p1 >> 24) & 1) << 2) | ((p1 >> 21) & 3)) << 6 | ((p1 >> 25) & 0x3f)) << 5 | ((p1 >> 16) & 0x1f)) << 1);
    v = (uint16_t)(v | ((p1 >> 31) & 1));
    s[1] = v;
    s[2] = (uint16_t)((p2 & 0xff) << 5);
    s[8] = (uint16_t)p3;
    s[9] = (uint16_t)(p3 >> 16);

    if ((v & 0x3000) == 0x1000 && (v & 0x3e) <= 0x14) {
        idx = (v >> 1) & 0x1f;
        bit = v & 1;
        if ((GAME_VAR(uint8_t, Place_State + idx * 0x90 + bit * 0xd44) & 0x20) != 0)
            return 0;
    }
    return CALL(Card_TryPlay, (uint32_t)(uintptr_t)s, 0);
}
