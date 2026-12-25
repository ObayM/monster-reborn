#include "../decomp.h"

/* adjustor thunk: forwards to Music_Close with this adjusted by the dword stored just before the object */
GAME_FN(0x490e50, THISCALL, uint32_t, Music_CloseThunk, (uint8_t *self)) {
    uint8_t *music = self - *(uint32_t *)(self - 4);
    return CALL(Music_Close, music);
}
