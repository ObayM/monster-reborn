#include "../decomp.h"

/* byte getter at offset 0x4 */
GAME_FN(0x403080, THISCALL, uint8_t, GetFlag_403080, (uint8_t *self)) {
    return *(uint8_t *)(self + 0x4);
}
