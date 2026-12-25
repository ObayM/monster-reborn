#include "../decomp.h"

GAME_FN(0x5be130, CDECLCALL, uint16_t, Language_Get, (void)) {
    return GAME_VAR(uint16_t, Language_Current);
}
