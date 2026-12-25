#include "../decomp.h"

/* constructor for a circular-list node: stores vtable and owner, links to itself when flag is set, else clears links */
GAME_FN(0x4779d0, THISCALL, uint32_t, SharedRef_ConstructTile, (uint32_t *self, uint32_t a, uint32_t flag)) {
    self[1] = a;
    self[0] = STR(0x5db7f8, "p}G");
    if ((uint8_t)flag != 0) {
        self[3] = (uint32_t)self;
        self[2] = (uint32_t)self;
        return (uint32_t)self;
    }
    self[3] = 0;
    self[2] = 0;
    return (uint32_t)self;
}
