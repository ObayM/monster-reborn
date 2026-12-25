#include "../decomp.h"

/* returns 1 when the word at Language_Current is zero */
GAME_FN(0x5be150, CDECLCALL, uint32_t, Language_IsJapanese, (void)) {
    return (uint32_t)(Language_Current == 0);
}
