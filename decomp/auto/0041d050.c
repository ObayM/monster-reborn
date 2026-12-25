#include "../decomp.h"

/* checks whether any of the sub-objects (this+0x160.. in two 0x460-byte groups) reports true via vtable slot 1 */
GAME_FN(0x41d050, THISCALL, uint32_t, CardViews_AnyMoving, (uint32_t self)) {
    uint32_t p;
    int i;
    if (CALL(CardViews_AnyCardMoving, self) & 0xff) {
        return 1;
    }
    p = self + 0x220;
    for (i = 0; i < 2; i++) {
        uint32_t a;
        a = p - 0xc0;
        if (CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, a, 0), 4), a) & 0xff) return 1;
        a = p;
        if (CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, a, 0), 4), a) & 0xff) return 1;
        a = p + 0xc0;
        if (CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, a, 0), 4), a) & 0xff) return 1;
        a = p + 0x180;
        if (CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, a, 0), 4), a) & 0xff) return 1;
        p += 0x460;
    }
    return 0;
}
