#include "../types/card_info.h"

/* scalar deleting destructor: lets go of the reference's object and frees the reference if flags & 1 */
GAME_FN(0x41afa0, THISCALL, uint32_t, TextLayoutRef_Delete, (TextLayoutRef *self, uint8_t flags)) {
    CALL(TextLayoutRef_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
