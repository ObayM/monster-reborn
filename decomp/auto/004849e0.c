#include "../decomp.h"

/* initializes the object, then optionally calls its cleanup routine */
GAME_FN(0x4849e0, THISCALL, uint32_t, TrunkScreen_Delete, (uint32_t self, uint32_t flags)) {
    CALL(TrunkScreen_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
