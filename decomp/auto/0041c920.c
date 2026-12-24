#include "../decomp.h"

/* initializes a widget from a parent: queries the parent via its vtable, sets size fields, then invokes this->vtbl[1](0xba, 0x16c) */
GAME_FN(0x41c920, THISCALL, uint32_t, sub_41c920_41c920, (uint32_t *self, uint32_t *parent)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *local_slot = (uint32_t *)(frame + 4);
    uint32_t *arg_slot = (uint32_t *)(frame + 0xc);
    uint32_t parent_val;
    uint32_t *parent_obj;
    uint32_t *vtable;

    *local_slot = (uint32_t)self;
    parent_val = *arg_slot;
    parent_obj = (uint32_t *)parent_val;
    self[0x19] = parent_val;

    vtable = (uint32_t *)(*parent_obj);
    CALL_THIS(vtable[0x38 / 4], parent_obj, local_slot, arg_slot);

    vtable = (uint32_t *)(*self);
    self[0x10] = 0x10;
    self[0x11] = 0x10;
    self[0x12] = 0x10;
    self[0x13] = *arg_slot - 0x20;
    self[0x18] = 0x13;
    FIELD(uint8_t, self, 0x50) = 0;
    return CALL_THIS(vtable[1], self, 0xba, 0x16c);
}
