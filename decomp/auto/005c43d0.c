#include "../decomp.h"

/* atoi's entry point, forwarding to the parser */
GAME_FN(0x5c43d0, CDECLCALL, uint32_t, Atoi_Wrapper, (const uint8_t *text)) {
    return (uint32_t)CALL(Atoi_Parse, text);
}
