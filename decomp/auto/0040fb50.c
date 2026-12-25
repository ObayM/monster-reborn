#include "../decomp.h"

/* scalar deleting destructor: cleans up, then frees the object if asked to */
GAME_FN(0x40fb50, THISCALL, uint32_t, GameMouse_Delete, (uint32_t self, uint8_t flags)) {
    CALL(GameMouse_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
