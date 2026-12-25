#include "../decomp.h"

/* checks two conditions on the given object, triggers a transition if either passes, then updates two embedded sub-objects */
GAME_FN(0x43faf0, THISCALL, uint32_t, YesNoDialog_HandleInput, (uint8_t *self, uint32_t *param)) {
    uint8_t ok;

    ok = (uint8_t)CALL_THIS(*(uint32_t *)(*(uint32_t *)param + 0x34), param);
    if (ok == 0) {
        ok = (uint8_t)CALL(Keys_IsPressed, (uint32_t)Keys_Object, 0x14);
    }
    if (ok != 0) {
        CALL_THIS(*(uint32_t *)(*(uint32_t *)param + 0x18), param);
        CALL(Popup_Close, self, 0);
        CALL(Sound_PlayMenu, 2);
    }
    CALL_THIS(*(uint32_t *)(*(uint32_t *)(self + 0xe8) + 0x30), self + 0xe8);
    return CALL_THIS(*(uint32_t *)(*(uint32_t *)(self + 0x120) + 0x30), self + 0x120);
}
