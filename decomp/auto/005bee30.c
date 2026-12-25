#include "../decomp.h"

/* one-time init of a sign/direction state: sets db2/db3 from previous db4, refreshes db4, clears dae, marks initialized */
GAME_FN(0x5bee30, CDECLCALL, void, sub_5bee30, (void)) {
    if (GAME_VAR(uint8_t, 0xa54db1) == 0) {
        uint8_t v = (uint8_t)(1 - (uint8_t)(GAME_VAR(uint8_t, 0xa54db4) << 1));
        GAME_VAR(uint8_t, 0xa54db3) = v;
        GAME_VAR(uint8_t, 0xa54db2) = v;
        GAME_VAR(uint8_t, 0xa54db4) = (uint8_t)CALL(Trunk_HasOlderCards);
        GAME_VAR(uint8_t, 0xa54dae) = 0;
        GAME_VAR(uint8_t, 0xa54db1) = 1;
    }
}
