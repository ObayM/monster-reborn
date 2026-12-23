#include "../decomp.h"

/* stores a 16-bit value into a global at 0xa582a2 */
GAME_FN(0x40caa0, CDECLCALL, void, sub_40caa0, (uint32_t value)) {
    GAME_VAR(uint16_t, 0xa582a2) = (uint16_t)value;
}
