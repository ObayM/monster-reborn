#include "../decomp.h"

/* dispatches an event/action on this object to a referenced interface object */
static uint32_t Vfn(void *obj, uint32_t off) {
    uint8_t *vt = *(uint8_t **)obj;
    return *(uint32_t *)(vt + off);
}

GAME_FN(0x473b80, THISCALL, void, QuestionWindow_Draw, (uint8_t *self, uint8_t *arg)) {
    uint32_t slot, a, d[2], b[2], c[4];

    uint8_t *obj60 = FIELD(uint8_t *, self, 0x60);
    slot = FIELD(uint32_t, self, 0xbc);
    CALL_THIS(Vfn(obj60, 0), obj60, &slot);

    uint8_t *obj10 = self + 0x10;
    CALL_THIS(Vfn(obj10, 8), obj10, slot, 0xffffffff);

    uint8_t *arr38 = FIELD(uint8_t *, self, 0x38);
    uint32_t idx1 = slot;
    *(uint32_t *)(arr38 + idx1 * 4) = 0;

    uint8_t *arr70 = FIELD(uint8_t *, self, 0x70);
    uint32_t idx2 = slot;
    uint8_t *objA = *(uint8_t **)(arr70 + idx2 * 8 + 4);
    CALL_THIS(Vfn(objA, 0x60), objA, 0, 0xff, 0);

    if (FIELD(uint32_t, self, 0xbc) == 1)
        return;

    CALL(Panel_GetOpeningRect, self,
              d, c, b, &a);

    uint32_t sw = FIELD(uint32_t, self, 0xc4);

    if (sw == 2) {
        slot = FIELD(uint32_t, self, 0xbc);
        uint8_t *obj60b = FIELD(uint8_t *, self, 0x60);
        CALL_THIS(Vfn(obj60b, 0), obj60b, &slot);
        CALL_THIS(Vfn(obj10, 8), obj10, slot, 0xffffffff);

        uint8_t *arr38b = FIELD(uint8_t *, self, 0x38);
        uint32_t idxWrite = slot;
        *(uint32_t *)(arr38b + idxWrite * 4) = 0;

        uint32_t x = FIELD(uint32_t, self, 0xa0);
        uint32_t y = FIELD(uint32_t, self, 0xa4);

        uint8_t *arr70b = FIELD(uint8_t *, self, 0x70);
        uint32_t idxUse = slot;
        uint8_t *objB = *(uint8_t **)(arr70b + idxUse * 8 + 4);
        CALL_THIS(Vfn(arg, 8), arg, objB, x, y, 0, 0, 0);

        int32_t i = 0;
        uint32_t ci = FIELD(uint32_t, self, 0x284);
        int32_t count = *(int32_t *)((uint8_t *)&GAME_VAR(uint32_t, ADDR(QuestionWindow_ButtonCounts)) + ci * 4);
        if (count > 0) {
            uint8_t *cur = self + 0xf0;
            do {
                CALL_THIS(Vfn(cur, 0xc), cur, arg);
                ci = FIELD(uint32_t, self, 0x284);
                i++;
                cur += 0xc8;
                count = *(int32_t *)((uint8_t *)&GAME_VAR(uint32_t, ADDR(QuestionWindow_ButtonCounts)) + ci * 4);
            } while (i < count);
        }
        return;
    }

    if (sw == 1 || sw == 3 || sw == 5) {
        slot = FIELD(uint32_t, self, 0xbc);
        uint8_t *obj60a = FIELD(uint8_t *, self, 0x60);
        CALL_THIS(Vfn(obj60a, 0), obj60a, &slot);
        CALL_THIS(Vfn(obj10, 8), obj10, slot, 0xffffffff);

        uint8_t *arr38a = FIELD(uint8_t *, self, 0x38);
        uint32_t idxWrite = slot;
        *(uint32_t *)(arr38a + idxWrite * 4) = 0;

        uint32_t y = FIELD(uint32_t, self, 0xa4) + d[1];
        uint32_t x = FIELD(uint32_t, self, 0xa0) + d[0];

        uint8_t *arr70a = FIELD(uint8_t *, self, 0x70);
        uint32_t idxUse = slot;
        uint8_t *objA2 = *(uint8_t **)(arr70a + idxUse * 8 + 4);
        CALL_THIS(Vfn(arg, 0x10), arg,
                  objA2, x, y, a,
                  c, b, 0);
    }
}
