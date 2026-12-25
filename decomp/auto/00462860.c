#include "../decomp.h"

/* per-frame update: syncs timing values, processes the active state and sub-objects, then polls timers */
GAME_FN(0x462860, THISCALL, uint32_t, SortPanel_Update, (uint8_t *self)) {
    uint32_t outA = 0, outB = 0;
    CALL(Panel_GetPosition, self, &outA, &outB);

    FIELD(uint32_t, self, 0xa4) = outB;
    uint32_t stateDiff = FIELD(uint32_t, self, 0xc4);
    stateDiff -= 2;
    FIELD(uint32_t, self, 0xa0) = outA;

    if (stateDiff == 0) {
        uint32_t ctx = (uint32_t)Game_Instance + 0x410u;
        uint32_t r = CALL(Keys_IsPressed, (void *)(uintptr_t)ctx, 0x14);
        uint32_t cond = ((uint8_t)r != 0);

        if (!cond) {
            uint32_t objAddr = FIELD(uint32_t, self, 0x9c);
            uint8_t *obj = (uint8_t *)(uintptr_t)objAddr;
            uint32_t vtAddr = FIELD(uint32_t, obj, 0x0);
            uint32_t fn = FIELD(uint32_t, (uint8_t *)(uintptr_t)vtAddr, 0x28);
            r = CALL_THIS(fn, obj);
            cond = ((uint8_t)r != 0);
        }

        if (cond) {
            if (FIELD(uint8_t, self, 0xc8) == 0) {
                uint32_t vtAddr = FIELD(uint32_t, self, 0x0);
                uint32_t fn = FIELD(uint32_t, (uint8_t *)(uintptr_t)vtAddr, 0x4);
                r = CALL_THIS(fn, self);
                if ((uint8_t)r == 0) {
                    FIELD(uint32_t, self, 0xc0) = 0;
                    FIELD(uint32_t, self, 0xc4) = 5;
                    uint32_t arg2 = FIELD(uint32_t, self, 0xb4);
                    uint32_t arg1 = FIELD(uint32_t, self, 0xb0);
                    CALL(PointerGlide_Start, (void *)(uintptr_t)Pointer_Object, arg1, arg2);
                }
            }
            CALL(Sound_Play, 0x10000002u, 0);
        }

        uint32_t type = FIELD(uint32_t, self, 0xbc);
        int32_t i = 0;
        if (GAME_VAR(int32_t, ADDR(SortPanel_ButtonCounts) + type * 4u) > 0) {
            for (;;) {
                uint32_t idx = (type * 7u + (uint32_t)i) * 8u;
                uint8_t *obj = (uint8_t *)((uintptr_t)self + 0xf0u + (uint32_t)i * 0xc8u);

                uint32_t y = GAME_VAR(uint32_t, 0x5db724 + idx);
                uint32_t x = GAME_VAR(uint32_t, ADDR(SortPanel_ButtonPositions) + idx);
                uint32_t arg2 = y + FIELD(uint32_t, self, 0xa4);
                uint32_t arg1 = x + FIELD(uint32_t, self, 0xa0);

                uint32_t vtAddr = FIELD(uint32_t, obj, 0x0);
                uint32_t fn = FIELD(uint32_t, (uint8_t *)(uintptr_t)vtAddr, 0x10);
                CALL_THIS(fn, obj, arg1, arg2);

                vtAddr = FIELD(uint32_t, obj, 0x0);
                fn = FIELD(uint32_t, (uint8_t *)(uintptr_t)vtAddr, 0x8);
                CALL_THIS(fn, obj);

                type = FIELD(uint32_t, self, 0xbc);
                i++;
                if (!(i < GAME_VAR(int32_t, ADDR(SortPanel_ButtonCounts) + type * 4u))) break;
            }
        }

        uint32_t type2 = FIELD(uint32_t, self, 0xbc);
        int32_t count2 = GAME_VAR(int32_t, ADDR(SortPanel_ButtonCounts) + type2 * 4u);
        if (count2 > 0) {
            int32_t j = 0;
            for (;;) {
                if (FIELD(uint8_t, self, 0x1b4u + (uint32_t)j * 0xc8u) != 0) {
                    FIELD(uint32_t, self, 0x668u + type2 * 4u) = (uint32_t)j;
                    FIELD(uint32_t, self, 0xc0) = 0;
                    FIELD(uint32_t, self, 0xc4) = 3;
                    uint32_t arg2 = FIELD(uint32_t, self, 0xb4);
                    uint32_t arg1 = FIELD(uint32_t, self, 0xb0);
                    CALL(PointerGlide_Start, (void *)(uintptr_t)Pointer_Object, arg1, arg2);
                    CALL(Sound_Play, 0x10000001u, 0);
                    break;
                }
                j++;
                if (!(j < count2)) break;
            }
        }
    }

    uint32_t g = (uint32_t)Keys_Object;
    uint32_t r = CALL(Keys_IsPressed, (void *)(uintptr_t)g, 2);
    if ((uint8_t)r != 0) {
        CALL(Panel_PointAtNextButton, self);
    } else {
        g = (uint32_t)Keys_Object;
        r = CALL(Keys_IsPressed, (void *)(uintptr_t)g, 4);
        if ((uint8_t)r != 0) {
            CALL(Panel_PointAtNextButton, self);
        }
    }

    g = (uint32_t)Keys_Object;
    r = CALL(Keys_IsPressed, (void *)(uintptr_t)g, 1);
    if ((uint8_t)r != 0) {
        CALL(Panel_PointAtPrevButton, self);
    } else {
        g = (uint32_t)Keys_Object;
        r = CALL(Keys_IsPressed, (void *)(uintptr_t)g, 3);
        if ((uint8_t)r != 0) {
            CALL(Panel_PointAtPrevButton, self);
        }
    }

    CALL(Panel_Update, self);
    return CALL(DeckTable_ApplySort, (void *)(uintptr_t)(uint32_t)DeckTable_Current);
}
