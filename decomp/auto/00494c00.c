#include "../decomp.h"

/* byte getter at offset 0x35 */
GAME_FN(0x494c00, THISCALL, uint8_t, MusicPlayer_IsPaused, (uint8_t *self)) {
    return *(uint8_t *)(self + 0x35);
}
