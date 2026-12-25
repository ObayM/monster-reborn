#include "../decomp.h"

GAME_FN(0x5798f0, CDECLCALL, void, Duel_ChangeFlag, (uint32_t idx, uint32_t val)) {
    if (((Duel_Flags >> (idx & 31)) & 1) != val) {
        CALL(Duel_SetFlag, idx, val);
        CALL(Event_Post, 0xc, idx, val, 0);
    }
}
