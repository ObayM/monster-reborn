#include "../decomp.h"

/* stores a global value at 0x5ebee4 */
GAME_FN(0x45e240, CDECLCALL, void, sub_45e240, (uint32_t value)) {
    GAME_VAR(uint32_t, 0x5ebee4) = value;
}
