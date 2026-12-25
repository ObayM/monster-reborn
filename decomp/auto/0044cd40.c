#include "../decomp.h"

/* destroys the object and conditionally frees its storage when flag bit 0 is set */
GAME_FN(0x44cd40, THISCALL, uint32_t, Object_Delete_44cd40, (uint32_t self, uint32_t flags)) {
    CALL(Object_Dtor, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
