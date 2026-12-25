#include "../decomp.h"

/* constructor for a list-node-like object: sets vtable and value; if flag is nonzero it links to itself, else clears links */
GAME_FN(0x486120, THISCALL, uint32_t, SharedRef_ConstructMessageBox, (uint32_t *self, uint32_t value, uint32_t flag)) {
    uint8_t f = (uint8_t)flag;
    self[1] = value;
    self[0] = ADDR(MessageBoxRef_Vtable);
    if (f != 0) {
        self[3] = (uint32_t)self;
        self[2] = (uint32_t)self;
        return (uint32_t)self;
    }
    self[3] = 0;
    self[2] = 0;
    return (uint32_t)self;
}
