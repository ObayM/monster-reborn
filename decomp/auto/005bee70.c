#include "../decomp.h"

/* returns the byte at offset 0x40 of the object pointed to by the global at 0x5f33e4 */
GAME_FN(0x5bee70, CDECLCALL, uint32_t, sub_5bee70, (void)) {
    return *(uint8_t *)(GAME_VAR(uint32_t, 0x5f33e4) + 0x40);
}
