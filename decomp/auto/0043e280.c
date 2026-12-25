#include "../decomp.h"

/* per-frame countdown update: steps the timer at +0x14 down by 0x20, firing virtual hooks, or triggers action when idle */
GAME_FN(0x43e280, THISCALL, void, Popup_UpdateFade, (void *self)) {
    uint32_t *vtbl = FIELD(uint32_t *, self, 0);
    if (FIELD(int32_t, self, 0x14) != 0) {
        int32_t v = FIELD(int32_t, self, 0x14) - 0x20;
        FIELD(int32_t, self, 0x14) = v;
        if (v == 0) {
            CALL_THIS(vtbl[0x24 / 4], self);
        }
        if (FIELD(int32_t, self, 0x14) <= -0x100) {
            vtbl = FIELD(uint32_t *, self, 0);
            CALL_THIS(vtbl[0x2c / 4], self);
            FIELD(uint8_t, self, 4) = 0;
            return;
        }
    } else {
        if (FIELD(uint8_t, self, 0x19) != 0) {
            uint32_t r = CALL_THIS(vtbl[0x1c / 4], self);
            if ((r & 0xff) != 0) {
                CALL(Popup_Close, self, FIELD(uint32_t, self, 0x10));
            }
        }
    }
}
