#include "../decomp.h"

/* moves the attribute selection with the arrow keys and redraws the name of the chosen attribute */
GAME_FN(0x442c00, THISCALL, void, AttributeDialog_Update, (uint8_t *self)) {
    CALL(Dialog_Update, (uint32_t)(uintptr_t)self);

    if (*(uint32_t *)(self + 0x194) != 0) {
        *(uint32_t *)(self + 0x190) += 1;
    }

    if (*(uint8_t *)(self + 0x19) != 0) {
        return;
    }

    if (*(uint32_t *)(self + 0x14) == 0) {
        int has;

        has = ((uint8_t)CALL(Keys_IsPressed, (uint32_t)Keys_Object, 3) != 0);
        if (!has) {
            has = ((uint8_t)CALL(Keys_IsPressed, (uint32_t)Keys_Object, 4) != 0);
        }

        if (has) {
            uint32_t idx;
            uint32_t out[2];
            uint32_t pair;
            uint8_t *pairp;
            uint32_t a, b;
            uint32_t ctx;

            if ((uint8_t)CALL(Keys_IsPressed, (uint32_t)Keys_Object, 3) != 0) {
                int32_t v = *(int32_t *)(self + 0x188);
                if (v < 1) {
                    idx = 5;
                } else {
                    idx = (uint32_t)v - 1u;
                }
            } else if ((uint8_t)CALL(Keys_IsPressed, (uint32_t)Keys_Object, 4) != 0) {
                int32_t v = *(int32_t *)(self + 0x188);
                if (v < 5) {
                    idx = (uint32_t)v + 1u;
                } else {
                    idx = 0;
                }
            } else {
                idx = out[0];   /* never set if neither key answers twice */
            }

            pair = CALL(AttributeDialog_GetSlotPos, (uint32_t)(uintptr_t)self,
                             (uint32_t)(uintptr_t)out, idx);
            pairp = (uint8_t *)(uintptr_t)pair;
            a = *(uint32_t *)pairp + 0x10u;
            b = *(uint32_t *)(pairp + 4) + 0x10u;

            ctx = Pointer_Object;
            CALL(PointerGlide_StartIfKeysUsed, ctx, 0, a, b);
            CALL(Sound_PlayMenu, 0);
        }
    }

    if ((*(int32_t *)(self + 0x188) >= 0) &&
        (*(int32_t *)(self + 0x188) != *(int32_t *)(self + 0x18c))) {
        /* a list node: table, object, next, prev */
        volatile uint32_t w[4];
        uint32_t obj_initial;
        uint32_t idx1;
        uint32_t r;
        uint32_t obj;
        uint32_t r2;
        uint32_t obj2;
        uint32_t obj3;
        uint32_t obj4;
        uint8_t *vec;
        uint32_t vt;
        uint32_t arg;
        uint32_t next;
        uint32_t prev;

        CALL(TextLayout_CreateStyle, (uint32_t)(uintptr_t)w);

        obj_initial = w[1];
        idx1 = *(uint32_t *)(self + 0x188) + 1u;
        r = CALL(Card_AttributeText, idx1);
        CALL(TextStyle_SetText, obj_initial, r);

        obj = w[1];
        r2 = CALL(Language_AdjustId, 1);
        *(uint32_t *)(obj + 0x1c) = r2;

        obj2 = w[1];
        *(uint8_t *)(obj2 + 0x58) = 1;

        obj3 = w[1];
        CALL(TextStyle_SetSize, obj3, 0x12);

        obj4 = w[1];
        *(uint32_t *)(obj4 + 0x24) = 0x80ff80;

        obj = w[1];
        *(uint32_t *)(obj + 0x04) = *(uint32_t *)(self + 0x2c);

        vec = self + 0x174;

        vt = *(uint32_t *)vec;
        arg = w[1];
        CALL_THIS(((uint32_t *)(uintptr_t)vt)[1], (uint32_t)(uintptr_t)vec, arg);

        vt = *(uint32_t *)vec;
        CALL_THIS(((uint32_t *)(uintptr_t)vt)[3], (uint32_t)(uintptr_t)vec);

        vt = *(uint32_t *)vec;
        CALL_THIS(((uint32_t *)(uintptr_t)vt)[4], (uint32_t)(uintptr_t)vec, 0xffffffffu);

        w[0] = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
        next = w[2];

        if (next != 0) {
            if (next == (uint32_t)(uintptr_t)&w[0]) {
                obj = w[1];
                if (obj != 0) {
                    vt = *(uint32_t *)(uintptr_t)obj;
                    CALL_THIS(((uint32_t *)(uintptr_t)vt)[0], obj, 1);
                }
            } else {
                prev = w[3];
                *(uint32_t *)(next + 0x0c) = prev;

                prev = w[3];
                next = w[2];
                *(uint32_t *)(prev + 0x08) = next;
            }
        }
    }
}
