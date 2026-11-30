#include "../decomp.h"

/* clears a byte flag and a 32-bit counter/handle */
GAME_FN(0x548110, CDECLCALL, void, sub_548110, (void)) {
    GAME_VAR(uint8_t, 0xa3ee20) = 0;
    GAME_VAR(uint32_t, 0xa3ee24) = 0;
}
