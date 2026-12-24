#include "../decomp.h"

/* stores a byte into the global at 0x5eca30 */
GAME_FN(0x4a8360, CDECLCALL, void, sub_4a8360, (uint32_t param_1)) {
    GAME_VAR(uint8_t, 0x5eca30) = (uint8_t)param_1;
}
