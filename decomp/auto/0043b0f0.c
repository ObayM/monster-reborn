#include "../decomp.h"

/* per-frame update: counts frames, handles up/down input to change an index, and refreshes five linked objects */
GAME_FN(0x43b0f0, THISCALL, void, sub_43b0f0, (void *self)) {
    CALL(sub_43e280, self);
    if (FIELD(uint32_t, self, 0x14) != 0) return;

    uint32_t c = FIELD(uint32_t, self, 0x3c);
    uint8_t flag = FIELD(uint8_t, self, 0x19);
    FIELD(uint32_t, self, 0x3c) = c + 1;
    if (flag != 0) return;

    uint8_t any = 0;
    if (CALL(Keys_IsPressed, (void *)GAME_VAR(uint32_t, Keys_Object), 1) & 0xff) any = 1;
    else if (CALL(Keys_IsPressed, (void *)GAME_VAR(uint32_t, Keys_Object), 3) & 0xff) any = 1;
    else if (CALL(Keys_IsPressed, (void *)GAME_VAR(uint32_t, Keys_Object), 2) & 0xff) any = 1;
    else if (CALL(Keys_IsPressed, (void *)GAME_VAR(uint32_t, Keys_Object), 4) & 0xff) any = 1;

    if (CALL(Keys_IsPressed, (void *)GAME_VAR(uint32_t, Keys_Object), 4) & 0xff) {
        if (FIELD(uint32_t, self, 0x1b8) == 4) {
            if (FIELD(uint8_t, self, 0x1fc) != 0) {
                int32_t a = (int32_t)FIELD(uint32_t, self, 0x214);
                int32_t b = (int32_t)FIELD(uint32_t, self, 0x21c);
                FIELD(uint32_t, self, 0x214) = (uint32_t)(a + (a < b ? 1 : 0));
            }
            CALL(sub_44ba90);
        } else {
            int32_t idx = (int32_t)FIELD(uint32_t, self, 0x1b8);
            int32_t lim = (int32_t)CALL(sub_43ab10, self) - 1;
            if (idx < lim) {
                FIELD(uint32_t, self, 0x1b8) = (uint32_t)(idx + 1);
            }
        }
    }

    if (CALL(Keys_IsPressed, (void *)GAME_VAR(uint32_t, Keys_Object), 3) & 0xff) {
        if (FIELD(uint32_t, self, 0x1b8) == 0) {
            if (FIELD(uint8_t, self, 0x1fc) != 0) {
                int32_t a = (int32_t)FIELD(uint32_t, self, 0x214);
                int32_t b = (int32_t)FIELD(uint32_t, self, 0x218);
                FIELD(uint32_t, self, 0x214) = (uint32_t)(a - (a > b ? 1 : 0));
            }
            CALL(sub_44ba90);
        } else {
            uint32_t a = FIELD(uint32_t, self, 0x1b8) - 1;
            FIELD(uint32_t, self, 0x1b8) = a;
        }
    }

    if (any) {
        CALL(sub_43abf0, self, FIELD(uint32_t, self, 0x1b8));
    }

    /* the original passes a pointer to its own 8-byte stack local at [esp_after_prologue+4] */
    uint8_t *out_slot = (uint8_t *)guest_frame() + 4;

    uint32_t i;
    for (i = 0; i < 5; i++) {
        uint32_t tgt = FIELD(uint32_t, self, 0x15c + i * 0x10);
        if (tgt != 0) {
            uint32_t p = CALL(sub_43aba0, self, out_slot, i);
            uint32_t v0 = *(uint32_t *)p;
            uint32_t v1 = *(uint32_t *)(p + 4);
            FIELD(uint32_t, (void *)tgt, 0x3c) = v1;
            FIELD(uint32_t, (void *)tgt, 0x38) = v0;
            FIELD(uint32_t, (void *)tgt, 0x28) = v0;
            FIELD(uint32_t, (void *)tgt, 0x30) = v0;
            FIELD(uint8_t, (void *)tgt, 0x22) = 1;
            FIELD(uint32_t, (void *)tgt, 0x2c) = v1;
            FIELD(uint32_t, (void *)tgt, 0x34) = v1;
        }
    }
}
