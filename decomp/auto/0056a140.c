#include "../decomp.h"

GAME_FN(0x56a140, CDECLCALL, uint32_t, Place_CanTribute, (uint32_t a, uint32_t b, int32_t c)) {
    uint32_t s = b & 1;
    int32_t r;
    if ((FIELD(uint16_t, ADDR(Place_Card), c * 144 + s * 3396) & 0xfff) == 0)
        return 0;
    if (c >= 5)
        return 0;
    r = (int32_t)CALL(Field_CountActiveBoth, 0x58a);
    if (r > 0)
        return 0;
    if (a != b) {
        r = (int32_t)CALL(Place_FindMark, b, c, 0x4c4);
        if (r < 0)
            return 0;
        if (FIELD(uint8_t, ADDR(Place_LinkValue), r * 2 + c * 144 + s * 3396) != a)
            return 0;
    }
    return 1;
}
