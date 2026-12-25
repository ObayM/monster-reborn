#include "../decomp.h"

/* Updates a slot index via a helper and invokes one of two object methods. */
GAME_FN(0x447e30, THISCALL, void, Button_Draw, (uint8_t *self, uint8_t *obj))
{
    uint32_t idx;
    uint32_t method_off;
    uint8_t *helper;
    uint32_t *helper_vtbl;
    uint32_t *vtable;
    uint8_t *arr;
    uint32_t x, y;
    uint8_t *fieldarr;
    uint32_t field;
    uint32_t *obj_vtbl;
    uint32_t *slot;

    if (self[0xc3] == 0) {
        return;
    }

    if (self[0xbc] != 0) {
        if (self[0xc5] == 0) {
            idx = self[0xbd];
            method_off = 8;
        } else if (self[0xc5] == 1) {
            idx = self[0xbd];
            method_off = 0xc;
        } else {
            return;
        }
    } else {
        if (self[0xc2] == 0) {
            return;
        }
        if (self[0xc5] == 0) {
            idx = 2;
            method_off = 8;
        } else if (self[0xc5] == 1) {
            idx = 2;
            method_off = 0xc;
        } else {
            return;
        }
    }

    helper = *(uint8_t **)(self + 0x60);
    helper_vtbl = *(uint32_t **)helper;

    slot = (uint32_t *)((uint8_t *)guest_frame() + 0xc);
    *slot = idx;
    CALL_THIS(helper_vtbl[0], helper, slot);
    idx = *slot;

    vtable = *(uint32_t **)(self + 0x10);
    CALL_THIS(vtable[2], self + 0x10, idx, 0xffffffffu);

    arr = *(uint8_t **)(self + 0x38);
    *(uint32_t *)(arr + idx * 4) = 0;

    x = *(uint32_t *)(self + 0xb0) + *(uint32_t *)(self + 0xac);
    y = *(uint32_t *)(self + 0xb8) + *(uint32_t *)(self + 0xb4);

    fieldarr = *(uint8_t **)(self + 0x70);
    field = *(uint32_t *)(fieldarr + idx * 8 + 4);

    obj_vtbl = *(uint32_t **)obj;
    CALL_THIS(*(uint32_t *)((uint8_t *)obj_vtbl + method_off), obj,
              field, x, y, 0, 0, 0);
}
