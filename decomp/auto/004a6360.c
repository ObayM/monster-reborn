#include "../decomp.h"

/* clears two global variables */
GAME_FN(0x4a6360, CDECLCALL, uint32_t, sub_4a6360, (void)) {
    GAME_VAR(uint8_t, 0x5f6d48) = 0;
    GAME_VAR(uint32_t, 0x5f6d4c) = 0;
    return 0;
}
