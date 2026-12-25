#include "../decomp.h"

/* forwards to Music_Close with this adjusted by the dword stored just before the object */
GAME_FN(0x490e50, THISCALL, uint32_t, Music_CloseThunk, (uint32_t *self)) {
    uint32_t adj = self[0 - 1];
    return CALL(Music_Close, (uint8_t *)self - adj);
}
