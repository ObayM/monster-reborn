#include "../decomp.h"

/* returns the low 16 bits of the global at 0xa585a4 */
GAME_FN(0x40cae0, CDECLCALL, uint32_t, sub_40cae0_40cae0, (void)) {
    return GAME_VAR(uint32_t, 0xa585a4) & 0xffff;
}
