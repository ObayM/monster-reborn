#include "../decomp.h"

/* adjustor thunk: forwards to the reader's vtable slot 0x20, or returns 0 when there is no reader */
GAME_FN(0x490e20, THISCALL, uint32_t, Music_GetFormat, (void *self)) {
    uint8_t *music = (uint8_t *)self - *(uint32_t *)((uint8_t *)self - 4);
    uint32_t reader = FIELD(uint32_t, music, -0x3c);
    if (reader == 0)
        return 0;
    return CALL_THIS(*(uint32_t *)(*(uint32_t *)reader + 0x20), reader);
}
