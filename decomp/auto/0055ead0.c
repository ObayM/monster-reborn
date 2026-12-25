#include "../decomp.h"

/* resets a flag, drives a COM media interface through stop/status/restart/start, and invokes the owner's handler on a specific error */
typedef struct Obj55ead0 Obj55ead0;
struct Obj55ead0 {
    uint32_t *vtbl;       /* 0x00 */
    uint32_t  obj;        /* 0x04  COM interface pointer */
    uint8_t   pad[0x10];  /* 0x08 */
    uint32_t  field_18;   /* 0x18 */
    uint8_t   field_1c;   /* 0x1c */
};
_Static_assert(offsetof(Obj55ead0, vtbl) == 0x00, "vtbl");
_Static_assert(offsetof(Obj55ead0, obj) == 0x04, "obj");
_Static_assert(offsetof(Obj55ead0, field_18) == 0x18, "field_18");
_Static_assert(offsetof(Obj55ead0, field_1c) == 0x1c, "field_1c");

static uint32_t ComVtblFn_55ead0(uint32_t obj, uint32_t off) {
    uint32_t vtbl = FIELD(uint32_t, (void *)obj, 0x00);
    return FIELD(uint32_t, (void *)vtbl, off);
}

GAME_FN(0x55ead0, THISCALL, uint32_t, Sound_PlayFromStart, (Obj55ead0 *self)) {
    uint32_t obj = self->obj;
    self->field_18 = 0;
    if (obj == 0) {
        return 1;
    }

    CALL_STD(ComVtblFn_55ead0(obj, 0x34), obj, 0);
    obj = self->obj;
    uint32_t out = (uint32_t)self;
    CALL_STD(ComVtblFn_55ead0(obj, 0x24), obj, &out);
    if (out & 1) {
        obj = self->obj;
        CALL_STD(ComVtblFn_55ead0(obj, 0x48), obj);
        obj = self->obj;
        CALL_STD(ComVtblFn_55ead0(obj, 0x34), obj, 0);
    }

    obj = self->obj;
    uint32_t res;
    if (self->field_1c != 0) {
        res = CALL_STD(ComVtblFn_55ead0(obj, 0x30), obj, 0, 0, 1);
    } else {
        res = CALL_STD(ComVtblFn_55ead0(obj, 0x30), obj, 0, 0, 0);
    }
    if (res == 0x88780096u) {
        return CALL_THIS(self->vtbl[0x4c / 4], self);
    }
    return 0;
}
