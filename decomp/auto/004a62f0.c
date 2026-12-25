#include "../decomp.h"

/* scalar deleting destructor: destroys the object, optionally frees its storage */
GAME_FN(0x4a62f0, THISCALL, uint32_t *, sub_4a62f0, (uint32_t *self, uint8_t flags)) {
    CALL(Destructor_4a6310, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
