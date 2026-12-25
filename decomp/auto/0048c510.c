#include "../types/game_mouse.h"
#include "../types/keys.h"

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
GAME_FN(0x48c510, THISCALL, int32_t, Balloon_Update, (Self48 *self)) {
    Inner48 *inner = &self->inner;
    uint32_t vtable;

    vtable = inner->vtbl;
    CALL_THIS(*(uint32_t *)(vtable + 0x10), inner, 1);

    vtable = inner->vtbl;
    if ((uint8_t)CALL_THIS(*(uint32_t *)(vtable + 0x14), inner) == 0)
        goto update;

    if (self->f11 == 0) {
        vtable = inner->vtbl;
        if ((uint8_t)CALL_THIS(*(uint32_t *)(vtable + 0x18), inner) == 0)
            goto update;
    }

    {
        uint32_t mouse = (uint32_t)Mouse_Object;
        uint32_t mouse_vtable = *(uint32_t *)mouse;
        if ((uint8_t)CALL_THIS(*(uint32_t *)(mouse_vtable + MOUSE_IS_PRESSED2), mouse) == 0) {
            if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) == 0)
                goto update;
        }
    }

    vtable = inner->vtbl;
    if ((uint8_t)CALL_THIS(*(uint32_t *)(vtable + 0x18), inner) != 0) {
        vtable = inner->vtbl;
        CALL_THIS(*(uint32_t *)(vtable + 0x1c), inner);
        vtable = inner->vtbl;
        CALL_THIS(*(uint32_t *)(vtable + 0x0c), inner);
    } else {
        self->f10 = 0;
        self->f11 = 0;
    }

update:
    {
        int32_t next = (int32_t)((uint32_t)self->counter + 1u);
        self->counter = next % 0x24;
        return next / 0x24;
    }
}
