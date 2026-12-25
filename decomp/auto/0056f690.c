#include "../decomp.h"

/* calls Duel_CalcCardValue(a, b, &out) and returns the second dword of the 12-byte out buffer */
GAME_FN(0x56f690, CDECLCALL, uint32_t, sub_56f690, (uint32_t a, uint32_t b)) {
    uint32_t buf[3];
    CALL(Duel_CalcCardValue, a, b, buf);
    return buf[1];
}
