#include "../decomp.h"

/* constructor for a circular-list node: sets the vtable and a value, and links to itself when the flag is nonzero */
GAME_FN(0x477730, THISCALL, void *, ListNode_Init_477730, (uint32_t *self, uint32_t value, uint32_t flag)) {
    uint8_t f = (uint8_t)flag;
    self[1] = value;
    self[0] = 0x5daa58;
    if (f != 0) {
        self[3] = (uint32_t)self;
        self[2] = (uint32_t)self;
        return self;
    }
    self[3] = 0;
    self[2] = 0;
    return self;
}
