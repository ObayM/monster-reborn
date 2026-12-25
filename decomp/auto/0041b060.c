#include "../decomp.h"

/* scalar deleting destructor: run destructor, free the object if the caller asks for it, return this */
GAME_FN(0x41b060, THISCALL, uint32_t, CardInfo_Delete, (uint32_t self, uint32_t flags)) {
    CALL(CardInfo_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
