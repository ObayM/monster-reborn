#include "../decomp.h"

/* checks a slot's flags, asks 0x56c210 for a replacement and then either calls Place_Destroy or 0x575750 */
GAME_FN(0x5743f0, CDECLCALL, uint32_t, sub_5743f0, (uint32_t p1, int32_t p2)) {
    uint32_t a = p1 & 1;
    uint32_t flags = FIELD(uint32_t, Place_Card, ((uint32_t)p2 * 0x24 + a * 0x351) * 4);
    if ((flags & 0xfff) == 0) {
        return 0;
    }
    uint32_t r = CALL(sub_56c210, p1, p2);
    if (r == p1) {
        return 0;
    }
    uint32_t idx = CALL(Field_FindFreeZone, r);
    if (idx == 0xffffffffu) {
        CALL(Place_Destroy, p1, p2, 1, 0);
        return 1;
    }
    uint32_t a2 = (((uint32_t)p2 & 0xff) << 8) | (p1 & 0xff);
    uint32_t a3 = ((idx & 0xff) << 8) | (r & 0xff);
    CALL(sub_575750, p1, a2, a3);
    return 1;
}
