#include "../types/chain.h"

/* Card Destruction: each player discards their hand and draws just as many cards */
GAME_FN(0x58e1f0, CDECLCALL, uint16_t, Run_CardDestruction, (Effect *effect)) {
    if (effect->negated) {
        return 0;
    }

    switch (CHAIN_STATE.run_step) {
    case 0x7e: {
        uint32_t turn = Duel_Phase & 1;
        CALL(Player_Draw, 1 - turn, effect->targets[1 - turn]);
        CALL(Trigger_Release);
        return 0x7d;
    }
    case 0x7f: {
        CALL(Trigger_Hold);
        uint32_t turn = Duel_Phase & 1;
        CALL(Player_Draw, turn, effect->targets[turn]);
        return 0x7e;
    }
    case 0x80:
        for (uint32_t pass = 0; pass < 2; pass++) {
            uint32_t player = (Duel_Phase & 1) ^ pass;
            volatile uint8_t *hand_count = &PLAYERS[player].hand_count;
            effect->targets[player] = *hand_count;
            uint32_t count = *hand_count;
            for (int32_t card = count - 1; card >= 0; card--)
                CALL(Hand_Discard, player, card, (FIELD(uint8_t, effect, 2) & 1) != player);
        }
        return 0x7f;
    }

    return 0;
}
