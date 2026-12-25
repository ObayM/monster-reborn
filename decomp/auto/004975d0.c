#include "../decomp.h"

/* byte getter at offset 0x64 */
GAME_FN(0x4975d0, THISCALL, uint8_t, Canvas_IsLoaded, (uint8_t *self)) {
    return *(uint8_t *)(self + 0x64);
}
