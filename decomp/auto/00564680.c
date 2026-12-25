#include "../decomp.h"

/* Moves the pointer past any spaces. */
GAME_FN(0x564680, STDCALL, uint32_t, Text_AtEnd, (uint8_t **text)) {
    return CALL(Parse_SkipSpace, text);
}
