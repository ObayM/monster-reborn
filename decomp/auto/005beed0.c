#include "../decomp.h"

/* returns the byte at offset 4 of the object pointed to by the global at 0xa53754 */
GAME_FN(0x5beed0, CDECLCALL, uint32_t, sub_5beed0, (void)) {
    uint8_t *p = (uint8_t *)GAME_VAR(uint32_t, 0xa53754);
    return p[4];
}
