#include "../decomp.h"

/* appends events from the replay to the list, one of them or all that are left */
GAME_FN(0x5bc580, CDECLCALL, void, Event_ReadReplay, (uint32_t all)) {
    if (!CALL(Replay_AtEnd)) {
        do {
            uint8_t *event = (uint8_t *)CALL(Replay_GetEvent);
            uint16_t number = FIELD(uint16_t, event, 0);
            uint16_t arg1 = FIELD(uint16_t, event, 2);
            uint16_t arg2 = FIELD(uint16_t, event, 4);
            uint16_t arg3 = FIELD(uint16_t, event, 6);
            CALL(Event_Append, number, arg1, arg2, arg3);
            CALL(Replay_Advance);
            if (all == 0)
                return;
        } while (!CALL(Replay_AtEnd));
    }
    Duel_SeatsHigh |= 2;
}
