#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if the delete flag bit is set */
GAME_FN(0x47d130, THISCALL, uint32_t, Object_DeleteScalar_47d130, (void *self, uint32_t flag)) {
    CALL_THIS(0x47ce00, self);
    if (((uint8_t)flag & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
