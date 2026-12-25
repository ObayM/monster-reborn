#include "../decomp.h"

/* A shared reference to a new surface holding a copy of this one. */
GAME_FN(0x54d940, THISCALL, uint32_t, Surface_CopyShared, (uint32_t self, uint32_t outAddr)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t out;
    uint32_t next, obj, prev, vtbl;
    uint32_t s8, s4, n2;

    *(uint32_t *)(frame + 0x0c) = 0;
    *(uint32_t *)(frame + 0x14) = CALL(Surface_MakeNew);
    *(uint32_t *)(frame + 0x10) = ADDR(SharedRef_LayerVtable);
    *(uint32_t *)(frame + 0x1c) = (uint32_t)(frame + 0x10);
    *(uint32_t *)(frame + 0x18) = (uint32_t)(frame + 0x10);

    vtbl = *(uint32_t *)self;
    CALL_THIS(*(uint32_t *)(vtbl + 0x38), self, (uint32_t)(frame + 0x8), (uint32_t)(frame + 0x4));

    obj = *(uint32_t *)(frame + 0x14);
    s8 = *(uint32_t *)(frame + 0x8);
    s4 = *(uint32_t *)(frame + 0x4);
    CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0x68), obj, s8, s4, 0);

    obj = *(uint32_t *)(frame + 0x14);
    CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0xc), obj, self, 0, 0, 0, 0, 0);

    out = outAddr;
    next = *(uint32_t *)(frame + 0x18);
    *(uint32_t *)(out + 0x0) = ADDR(SharedRef_LayerVtable);
    if (next != 0) {
        *(uint32_t *)(out + 0x8) = (uint32_t)(frame + 0x10);
        prev = *(uint32_t *)(frame + 0x1c);
        *(uint32_t *)(out + 0xc) = prev;
        *(uint32_t *)(prev + 0x8) = out;
        next = *(uint32_t *)(frame + 0x18);
        *(uint32_t *)(frame + 0x1c) = out;
    } else {
        *(uint32_t *)(out + 0x8) = 0;
        *(uint32_t *)(out + 0xc) = 0;
    }

    obj = *(uint32_t *)(frame + 0x14);
    *(uint32_t *)(frame + 0x0c) = 1;
    *(uint32_t *)(out + 0x4) = obj;
    *(uint32_t *)(frame + 0x10) = ADDR(SharedRef_LayerVtable);

    if (next != 0) {
        if (next == (uint32_t)(frame + 0x10)) {
            if (obj != 0) {
                CALL_THIS(*(uint32_t *)(*(uint32_t *)obj), obj, 1);
            }
        } else {
            prev = *(uint32_t *)(frame + 0x1c);
            *(uint32_t *)(next + 0xc) = prev;
            prev = *(uint32_t *)(frame + 0x1c);
            n2 = *(uint32_t *)(frame + 0x18);
            *(uint32_t *)(prev + 0x8) = n2;
        }
    }
    return out;
}
