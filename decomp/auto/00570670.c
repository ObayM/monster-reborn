#include "../types/duel.h"

GAME_FN(0x570670, CDECLCALL, void, Duel_SetFlag, (uint32_t flag, int32_t on)) {
    if (on != 0) {
        DUEL.flags |= 1u << (flag & 31);
        return;
    }
    DUEL.flags &= ~(1u << (flag & 31));
}
