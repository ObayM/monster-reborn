#include "../types/chain.h"

/* Both players discard their hands and then draw five cards */
GAME_FN(0x5860e0, CDECLCALL, uint16_t, Run_MorphingJar, (Effect *effect)) {
    if (effect->negated)
        return 0;
    switch (CHAIN_STATE.run_step) {
    case 0x80:
        if (PLAYER_OF(effect->player)->hand_count != 0) {
            CALL(Hand_Discard, effect->player, 0, 0);
            return 0x80;
        }
        return 0x7f;
    case 0x7f:
        if (PLAYER_OF(1 - effect->player)->hand_count == 0)
            return 0x7e;
        CALL(Hand_Discard, 1 - effect->player, 0, 1);
        return 0x7f;
    case 0x7e:
        CALL(Trigger_Hold);
        CALL(Player_Draw, effect->player, 5);
        return 0x7d;
    case 0x7d:
        CALL(Player_Draw, 1 - effect->player, 5);
        CALL(Trigger_Release);
        return 0x7c;
    default:
        return 0;
    }
}
