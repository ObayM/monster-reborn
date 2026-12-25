#include "../decomp.h"

/* forwards to the object stored at this+0x08; callers only use the returned AL */
GAME_FN(0x45af70, THISCALL, uint8_t, Field_Forward, (uint8_t *self)) {
    return (uint8_t)CALL(GetFlag_4975d0, FIELD(uint32_t, self, 0x8));
}
