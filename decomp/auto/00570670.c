#include "../decomp.h"

GAME_FN(0x570670, CDECLCALL, void, Duel_SetFlag, (uint32_t bit, int32_t on)) {
    if (on != 0) {
        Duel_Flags |= 1u << (bit & 31);
        return;
    }
    Duel_Flags &= ~(1u << (bit & 31));
}
