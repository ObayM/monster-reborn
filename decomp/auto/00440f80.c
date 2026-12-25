#include "../decomp.h"

/* per-frame update: bumps counter at 0x178 when flag 0x19 is set, otherwise on state 0x14==0 reponses to two flag checks, moves/dispatches event 0 */
GAME_FN(0x440f80, THISCALL, void, CoinDialog_Update, (uint8_t *self)) {
    CALL(Dialog_Update, self);
    if (*(uint8_t *)(self + 0x19) != 0) {
        uint32_t v = *(uint32_t *)(self + 0x178);
        v = v + 1;
        *(uint32_t *)(self + 0x178) = v;
        return;
    }
    if (*(uint32_t *)(self + 0x14) == 0) {
        uint32_t x;
        if ((CALL(Keys_IsPressed, (uint32_t)Keys_Object, 3) & 0xff) != 0) {
            x = *(uint32_t *)(self + 0x1c) - 0x32;
        } else {
            if ((CALL(Keys_IsPressed, (uint32_t)Keys_Object, 4) & 0xff) == 0) {
                return;
            }
            x = *(uint32_t *)(self + 0x1c) + 0x32;
        }
        int32_t h = *(int32_t *)(self + 0x30);
        uint32_t off20 = *(uint32_t *)(self + 0x20);
        uint32_t y = (uint32_t)(h / 2) + off20 - 0x19;
        CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, off20, x, y);
        CALL(Sound_PlayMenu, 0);
    }
}
