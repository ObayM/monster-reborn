#include "../decomp.h"

/* stores two constant fields at offsets 0x18 and 0x1c of the object */
GAME_FN(0x43c720, THISCALL, void, Pile_StartShuffle, (void *self)) {
    FIELD(uint32_t, self, 0x18) = 6;
    FIELD(uint32_t, self, 0x1c) = 0x140;
}
