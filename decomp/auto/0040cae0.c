#include "../decomp.h"

/* returns the low 16 bits of the global at Selection_Count */
GAME_FN(0x40cae0, CDECLCALL, uint32_t, sub_40cae0, (void)) {
    return GAME_VAR(uint32_t, ADDR(Selection_Count)) & 0xffff;
}
