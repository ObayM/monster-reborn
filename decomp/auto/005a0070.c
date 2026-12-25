#include "../decomp.h"

GAME_FN(0x5a0070, CDECLCALL, uint32_t, Menu_CanUsePile, (uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t r = CALL(EndPhase_FindSearchCard, a, b, c);
    return r != 0 ? 8 : 0;
}
