#include "../decomp.h"

/* hit-tests a UI entry and invokes the entry's handler */
typedef struct Obj4881e0 Obj4881e0;
struct Obj4881e0 {
    uint8_t pad0[0x1c];  /* 0x00 */
    int32_t f1c;         /* 0x1c */
    int32_t f20;         /* 0x20 */
    uint8_t pad24[0x0c]; /* 0x24 */
    int32_t f30;         /* 0x30 */
    uint8_t pad34[0x28]; /* 0x34 */
    uint32_t f5c;        /* 0x5c */
    uint8_t pad60[0x04]; /* 0x60 */
    uint32_t f64;        /* 0x64 */
    uint8_t pad68[0x1c]; /* 0x68 */
    uint32_t f84;        /* 0x84 */
    uint8_t pad88[0x24]; /* 0x88 */
    uint32_t fac;        /* 0xac */
    uint8_t padb0[0x0c]; /* 0xb0 */
    uint32_t fbc;        /* 0xbc */
};
_Static_assert(offsetof(Obj4881e0, f1c) == 0x1c, "f1c");
_Static_assert(offsetof(Obj4881e0, f20) == 0x20, "f20");
_Static_assert(offsetof(Obj4881e0, f30) == 0x30, "f30");
_Static_assert(offsetof(Obj4881e0, f5c) == 0x5c, "f5c");
_Static_assert(offsetof(Obj4881e0, f64) == 0x64, "f64");
_Static_assert(offsetof(Obj4881e0, f84) == 0x84, "f84");
_Static_assert(offsetof(Obj4881e0, fac) == 0xac, "fac");
_Static_assert(offsetof(Obj4881e0, fbc) == 0xbc, "fbc");

GAME_FN(0x4881e0, THISCALL, int32_t, sub_4881e0, (Obj4881e0 *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *slot10 = (uint32_t *)(frame + 0x10);
    uint32_t *slot14 = (uint32_t *)(frame + 0x14);
    uint32_t *slot18 = (uint32_t *)(frame + 0x18);
    uint32_t *slot1c = (uint32_t *)(frame + 0x1c);
    uint32_t *slot20 = (uint32_t *)(frame + 0x20);
    uint32_t *slot24 = (uint32_t *)(frame + 0x24);

    uint32_t globalObj = GAME_VAR(uint32_t, 0x5f33e0);
    uint32_t globalVt = *(uint32_t *)(uintptr_t)globalObj;
    CALL_THIS(*(uint32_t *)(uintptr_t)(globalVt + 4), globalObj,
              (uint32_t)(uintptr_t)slot1c,
              (uint32_t)(uintptr_t)slot14);

    int32_t f30v = self->f30;
    int32_t f20v = self->f20;
    int32_t half30 = f30v / 2;
    int32_t ebx = (int32_t)((uint32_t)f20v - (uint32_t)half30);
    *slot10 = 0;
    *slot18 = (uint32_t)((uint32_t)f30v + (uint32_t)ebx);

    uint32_t allocObj = self->fac;
    uint32_t allocVt = *(uint32_t *)(uintptr_t)allocObj;
    CALL_THIS(*(uint32_t *)(uintptr_t)allocVt, allocObj,
              (uint32_t)(uintptr_t)slot10);

    uint32_t member = (uint32_t)(uintptr_t)((uint8_t *)self + 0x5c);
    uint32_t memberVt = self->f5c;
    CALL_THIS(*(uint32_t *)(uintptr_t)(memberVt + 8), member,
              *slot10, 0xffffffffu);

    *(uint32_t *)(uintptr_t)(self->f84 + *slot10 * 4u) = 0;

    uint32_t elemArr = self->fbc;
    uint32_t elem = *(uint32_t *)(uintptr_t)(elemArr + *slot10 * 8u + 4u);
    uint32_t elemVt = *(uint32_t *)(uintptr_t)elem;
    CALL_THIS(*(uint32_t *)(uintptr_t)(elemVt + 0x38), elem,
              (uint32_t)(uintptr_t)slot20,
              (uint32_t)(uintptr_t)slot24);

    int32_t half20 = (int32_t)*slot20 / 2;
    int32_t ebp = (int32_t)((uint32_t)self->f1c - (uint32_t)half20);

    if ((int32_t)*slot14 < (int32_t)*slot18) {
        uint32_t p64 = self->f64;
        *slot10 = 0;
        int32_t coord = *(int32_t *)(uintptr_t)(p64 + 4);

        allocObj = self->fac;
        allocVt = *(uint32_t *)(uintptr_t)allocObj;
        CALL_THIS(*(uint32_t *)(uintptr_t)allocVt, allocObj,
                  (uint32_t)(uintptr_t)slot10);

        memberVt = self->f5c;
        CALL_THIS(*(uint32_t *)(uintptr_t)(memberVt + 8), member,
                  *slot10, 0xffffffffu);

        *(uint32_t *)(uintptr_t)(self->f84 + *slot10 * 4u) = 0;

        elemArr = self->fbc;
        elem = *(uint32_t *)(uintptr_t)(elemArr + *slot10 * 8u + 4u);

        int32_t rem = coord % 1000;
        int32_t arg2 = (int32_t)((uint32_t)rem - (uint32_t)ebx + *slot14);
        int32_t arg1 = (int32_t)(*slot1c - (uint32_t)ebp);

        elemVt = *(uint32_t *)(uintptr_t)elem;
        uint32_t ret = CALL_THIS(*(uint32_t *)(uintptr_t)(elemVt + 0x6c), elem,
                                 (uint32_t)arg1, (uint32_t)arg2);
        return (ret != 0) ? 1 : 0;
    } else {
        uint32_t p64 = self->f64;
        allocObj = self->fac;
        *slot10 = 1;
        int32_t coord = *(int32_t *)(uintptr_t)(p64 + 0xc);
        allocVt = *(uint32_t *)(uintptr_t)allocObj;

        CALL_THIS(*(uint32_t *)(uintptr_t)allocVt, allocObj,
                  (uint32_t)(uintptr_t)slot10);

        memberVt = self->f5c;
        CALL_THIS(*(uint32_t *)(uintptr_t)(memberVt + 8), member,
                  *slot10, 0xffffffffu);

        *(uint32_t *)(uintptr_t)(self->f84 + *slot10 * 4u) = 0;

        elemArr = self->fbc;
        elem = *(uint32_t *)(uintptr_t)(elemArr + *slot10 * 8u + 4u);

        int32_t arg2 = (int32_t)((uint32_t)coord - *slot18 + *slot14);
        int32_t arg1 = (int32_t)(*slot1c - (uint32_t)ebp);

        elemVt = *(uint32_t *)(uintptr_t)elem;
        uint32_t ret = CALL_THIS(*(uint32_t *)(uintptr_t)(elemVt + 0x6c), elem,
                                 (uint32_t)arg1, (uint32_t)arg2);
        return (ret != 0) ? 1 : 0;
    }
}
