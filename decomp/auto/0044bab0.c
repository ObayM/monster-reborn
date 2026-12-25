#include "../decomp.h"

/* looks up a 16-byte entry by index and returns its field at +4, or a default pointer */
GAME_FN(0x44bab0, CDECLCALL, uint32_t, sub_44bab0, (int32_t index)) {
    uint32_t p = (uint32_t)index << 4;
    p += 0x5f3260;
    p = FIELD(uint32_t, p, 0x4);
    if (p == 0) {
        p = ADDR(String_Empty);
    }
    return p;
}
