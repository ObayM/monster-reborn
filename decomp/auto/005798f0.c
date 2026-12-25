#include "../types/events.h"

GAME_FN(0x5798f0, CDECLCALL, void, Duel_ChangeFlag, (uint32_t flag, uint32_t on)) {
    if (((Duel_Flags >> (flag & 31)) & 1) != on) {
        CALL(Duel_SetFlag, flag, on);
        CALL(Event_Post, EVENT_SET_DUEL_FLAG, flag, on, 0);
    }
}
