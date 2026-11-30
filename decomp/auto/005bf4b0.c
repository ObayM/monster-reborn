#include "../decomp.h"

/* resets two fields on the object referenced by the global at 0x5f33e4 */
GAME_FN(0x5bf4b0, CDECLCALL, void, sub_5bf4b0, (void)) {
    uint8_t *p = (uint8_t *)GAME_VAR(uint32_t, 0x5f33e4);
    *(uint32_t *)(p + 0x108) = 0;
    *(uint8_t *)(p + 0x10c) = 1;
}
