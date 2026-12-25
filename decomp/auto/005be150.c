#include "../decomp.h"

/* returns 1 when the word at Language_Current is zero */
GAME_FN(0x5be150, CDECLCALL, uint32_t, sub_5be150, (void)) {
    return (uint32_t)(GAME_VAR(uint16_t, Language_Current) == 0);
}
