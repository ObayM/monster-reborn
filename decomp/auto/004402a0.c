#include "../decomp.h"

/* updates the active item selection from input, notifies the scene, and handles item activation */
GAME_FN(0x4402a0, THISCALL, void, sub_4402a0, (uint8_t *self)) {
    int32_t i;
    uint8_t *frame;
    uint32_t vt;

    CALL(sub_43e280, self);

    if (FIELD(uint8_t, self, 0x19) != 0) {
        return;
    }
    if (FIELD(uint32_t, self, 0x14) != 0) {
        return;
    }

    vt = FIELD(uint32_t, self, 0x48);
    CALL_THIS(*(uint32_t *)(vt + 0x10), self + 0x48, 0xffffffffu);

    i = 0;
    while (i < FIELD(int32_t, self, 0xe8)) {
        uint32_t base = FIELD(uint32_t, self, 0xf8);
        uint32_t arg2 = FIELD(uint32_t, self, 0x20);
        uint32_t arg1 = FIELD(uint32_t, self, 0x1c);
        uint32_t item = *(uint32_t *)(base + (((uint32_t)i) << 4) + 4);
        uint32_t ivt = *(uint32_t *)item;

        CALL_THIS(*(uint32_t *)(ivt + 4), (void *)item, arg1, arg2);
        i++;
    }

    frame = (uint8_t *)guest_frame();

    if ((uint8_t)CALL(Keys_IsPressed, (void *)GAME_VAR(uint32_t, Keys_Object), 1) != 0) {
        int32_t idx = FIELD(int32_t, self, 0xec);
        uint32_t base;
        uint32_t item;
        uint32_t ivt;
        uint32_t baseX, dx, dy, x, baseY, y;

        idx -= (idx > 0) ? 1 : 0;
        FIELD(int32_t, self, 0xec) = idx;

        base = FIELD(uint32_t, self, 0xf8);
        item = *(uint32_t *)(base + (((uint32_t)idx) << 4) + 4);
        ivt = *(uint32_t *)item;

        CALL_THIS(*(uint32_t *)(ivt + 0x10), (void *)item, frame + 0x10, frame + 0x14);

        baseX = FIELD(uint32_t, self, 0x1c);
        dx = *(uint32_t *)(frame + 0x10);
        dy = *(uint32_t *)(frame + 0x14);
        x = baseX + dx;
        baseY = FIELD(uint32_t, self, 0x20);
        y = baseY + dy;

        CALL(sub_47fc80, GAME_VAR(uint32_t, Pointer_Object), 0, x, y);
        CALL(Sound_PlayMenu, 0);
    }
    else if ((uint8_t)CALL(Keys_IsPressed, (void *)GAME_VAR(uint32_t, Keys_Object), 2) != 0) {
        int32_t limit = (int32_t)((uint32_t)FIELD(int32_t, self, 0xe8) - 1u);
        int32_t idx = FIELD(int32_t, self, 0xec);
        uint32_t base;
        uint32_t item;
        uint32_t ivt;
        uint32_t baseX, dx, dy, x, baseY, y;

        idx += (idx < limit) ? 1 : 0;
        FIELD(int32_t, self, 0xec) = idx;

        base = FIELD(uint32_t, self, 0xf8);
        item = *(uint32_t *)(base + (((uint32_t)idx) << 4) + 4);
        ivt = *(uint32_t *)item;

        CALL_THIS(*(uint32_t *)(ivt + 0x10), (void *)item, frame + 0x14, frame + 0x10);

        baseX = FIELD(uint32_t, self, 0x1c);
        dx = *(uint32_t *)(frame + 0x14);
        dy = *(uint32_t *)(frame + 0x10);
        x = baseX + dx;
        baseY = FIELD(uint32_t, self, 0x20);
        y = baseY + dy;

        CALL(sub_47fc80, GAME_VAR(uint32_t, Pointer_Object), 0, x, y);
        CALL(Sound_PlayMenu, 0);
    }

    i = 0;
    while (i < FIELD(int32_t, self, 0xe8)) {
        uint32_t base = FIELD(uint32_t, self, 0xf8);
        uint32_t item = *(uint32_t *)(base + (((uint32_t)i) << 4) + 4);

        if (*(uint32_t *)(item + 0x28) != 0) {
            if ((uint8_t)CALL(Keys_IsPressed, (void *)GAME_VAR(uint32_t, Keys_Object), 6) != 0) {
                base = FIELD(uint32_t, self, 0xf8);
                item = *(uint32_t *)(base + (((uint32_t)i) << 4) + 4);
                CALL(sub_43e5e0, (void *)item);
                break;
            }
        }
        i++;
    }

    i = 0;
    while (i < FIELD(int32_t, self, 0xe8)) {
        uint32_t base = FIELD(uint32_t, self, 0xf8);
        uint32_t item = *(uint32_t *)(base + (((uint32_t)i) << 4) + 4);

        if (*(uint8_t *)(item + 0x26) != 0) {
            FIELD(uint8_t, self, 0x19) = 1;
            FIELD(uint32_t, self, 0x10) = (uint32_t)i;
            CALL(Sound_PlayMenu, 1);
        }
        i++;
    }
}
