#include "../types/net.h"

/* one held trigger question is let go */
GAME_FN(0x579890, CDECLCALL, void, Trigger_Release, (void)) {
    uint32_t state = Trigger_State;
    if ((state & 0x8000) == 0) {
        uint8_t phase = Duel_Phase;
        if ((phase & 0x10) != 0 && ((Duel_Seats ^ phase) & 1) != 0) {
            uint32_t release = 0;
            CALL(Net_Send, NET_TRIGGER_HOLD, &release, 2);
            return;
        }
        /* one less trigger is held: only the low byte counts down */
        uint8_t low = GAME_VAR(uint8_t, ADDR(Trigger_State));
        GAME_VAR(uint16_t, ADDR(Trigger_State)) ^= (uint16_t)(((state - 1) ^ low) & 0xff);
    }
}
