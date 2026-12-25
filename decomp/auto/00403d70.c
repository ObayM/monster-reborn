#include "../decomp.h"

/* checks state and packet size to raise one of two UI/message errors */
GAME_FN(0x403d70, CDECLCALL, void, Duel_PlaySizeCue, (uint32_t a, int32_t b)) {
    if (CALL(Duel_IsMode6) == 0) {
        if (CALL(Duel_IsNetGame) == 0) {
            uint8_t inverted = (uint8_t)~Duel_Seats;
            if (a == (uint32_t)(inverted & 1)) {
                if (b == 0x40) {
                    CALL(Sound_Play, 0x10000031u, 0);
                    return;
                }
            } else if (b == 0x80) {
                CALL(Sound_Play, 0x10000056u, 0);
            }
        }
    }
}
