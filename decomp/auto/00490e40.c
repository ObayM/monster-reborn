#include "../decomp.h"

/* adjustor thunk: applies the offset stored before the object plus a fixed -0x6c bias, then forwards the flags */
GAME_FN(0x490e40, THISCALL, uint32_t, Music_DeleteThunk, (uint8_t *self, uint32_t flags)) {
    uint8_t *music = self - *(uint32_t *)(self - 4) - 0x6c;
    return CALL(Music_Delete, music, flags);
}
