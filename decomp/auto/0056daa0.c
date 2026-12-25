#include "../decomp.h"

GAME_FN(0x56daa0, CDECLCALL, int32_t, Place_CountMarks, (uint32_t side, int32_t slot, int16_t id)) {
    uint32_t s = side & 1;
    int32_t n = 0;
    int32_t cnt = 0;
    uint32_t base = (uint32_t)slot * 0x90 + s * 0xd44;
    if (GAME_VAR(uint16_t, ADDR(Place_LinkCount) + base) == 0)
        return 0;
    uint32_t p = ADDR(Place_LinkKind) + base;
    do {
        uint32_t t = GAME_VAR(uint8_t, p) & 0xf;
        uint16_t c = GAME_VAR(uint16_t, p - 0x40);
        if (t == 3 || (t > 10 && t < 14)) {
            int16_t r = (int16_t)CALL(Card_Kind, (uint32_t)c);
            if (r == id)
                cnt++;
        }
        n++;
        p += 2;
    } while (n < (int32_t)GAME_VAR(uint16_t, ADDR(Place_LinkCount) + base));
    return cnt;
}
