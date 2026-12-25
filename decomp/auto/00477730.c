#include "../decomp.h"

/* constructor for a circular-list node: sets the vtable and a value, and links to itself when the flag is nonzero */
GAME_FN(0x477730, THISCALL, void *, SharedRef_ConstructMouse, (uint32_t *self, uint32_t value, uint32_t flag)) {
    uint8_t f = (uint8_t)flag;
    self[1] = value;
    self[0] = ADDR(SharedRef_MouseVtable);
    if (f != 0) {
        self[3] = (uint32_t)self;
        self[2] = (uint32_t)self;
        return self;
    }
    self[3] = 0;
    self[2] = 0;
    return self;
}
