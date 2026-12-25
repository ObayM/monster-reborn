#include "../decomp.h"

/* looks up a 16-byte entry by index and returns its field at +4, or a default pointer */
GAME_FN(0x44bab0, CDECLCALL, uint32_t, Lan_GetName, (int32_t index)) {
    uint32_t p = (uint32_t)index << 4;
    p += ADDR(Lan_MyName);
    p = FIELD(uint32_t, p, 0x4);
    if (p == 0) {
        p = ADDR(String_Empty);
    }
    return p;
}
