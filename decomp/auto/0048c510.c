#include "../decomp.h"

typedef struct Inner48 Inner48;
struct Inner48 {
    uint32_t vtbl; /* 0x00 */
};

typedef struct Self48 Self48;
struct Self48 {
    uint8_t pad0[0x10];
    uint8_t f10;          /* 0x10 */
    uint8_t f11;          /* 0x11 */
    uint8_t pad12[2];
    int32_t counter;      /* 0x14 */
    uint8_t pad18[0x8c];  /* 0x18..0xa3 */
    Inner48 inner;        /* 0xa4 */
};
_Static_assert(offsetof(Self48, f10) == 0x10 && offsetof(Self48, f11) == 0x11 &&
               offsetof(Self48, counter) == 0x14 && offsetof(Self48, inner) == 0xa4, "Self48");

/* ticks an inner state machine, conditionally advances it, and bumps a mod-36 counter */
GAME_FN(0x48c510, THISCALL, int32_t, sub_48c510_48c510, (Self48 *self)) {
    Inner48 *inner = &self->inner;
    uint32_t vt;

    vt = inner->vtbl;
    CALL_THIS(*(uint32_t *)(vt + 0x10), inner, 1);

    vt = inner->vtbl;
    if ((uint8_t)CALL_THIS(*(uint32_t *)(vt + 0x14), inner) == 0)
        goto update;

    if (self->f11 == 0) {
        vt = inner->vtbl;
        if ((uint8_t)CALL_THIS(*(uint32_t *)(vt + 0x18), inner) == 0)
            goto update;
    }

    {
        uint32_t obj = GAME_VAR(uint32_t, 0x5f33e0);
        uint32_t ovt = *(uint32_t *)obj;
        if ((uint8_t)CALL_THIS(*(uint32_t *)(ovt + 0x2c), obj) == 0) {
            if ((uint8_t)CALL_THIS(0x5664a0, GAME_VAR(uint32_t, 0x5f33bc), 6) == 0)
                goto update;
        }
    }

    vt = inner->vtbl;
    if ((uint8_t)CALL_THIS(*(uint32_t *)(vt + 0x18), inner) != 0) {
        vt = inner->vtbl;
        CALL_THIS(*(uint32_t *)(vt + 0x1c), inner);
        vt = inner->vtbl;
        CALL_THIS(*(uint32_t *)(vt + 0x0c), inner);
    } else {
        self->f10 = 0;
        self->f11 = 0;
    }

update:
    {
        int32_t v = (int32_t)((uint32_t)self->counter + 1u);
        self->counter = v % 0x24;
        return v / 0x24;
    }
}
