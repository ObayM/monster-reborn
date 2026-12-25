#include "../decomp.h"

/* byte getter at offset 0x5 */
GAME_FN(0x412040, THISCALL, uint8_t, Thread_GetFlag5, (uint8_t *self)) {
    return self[5];
}
