#include "../decomp.h"

/* stores a 16-bit value into the global word at 0x5efbc8 */
GAME_FN(0x5be140, CDECLCALL, void, sub_5be140, (int16_t param_1)) {
    GAME_VAR(uint16_t, 0x5efbc8) = param_1;
}
