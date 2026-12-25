#include "../decomp.h"

/* scalar deleting destructor: destroys the object, then frees it if flags bit 0 is set */
GAME_FN(0x44cc20, THISCALL, uint32_t, CardPictures_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(CardArt_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
