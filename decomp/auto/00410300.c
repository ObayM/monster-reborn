#include "../decomp.h"

/* destructor: tears the game down, then frees it unless only the base part was wanted */
GAME_FN(0x410300, THISCALL, uint32_t, Game_Delete, (uint8_t *self, uint32_t flags)) {
    CALL(Game_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
