#include "../decomp.h"

GAME_FN(0x5a9050, CDECLCALL, uint32_t, Discard_GetLeft, (void)) {
    return GAME_VAR(uint32_t, Discard_Left) & 0xff;
}
