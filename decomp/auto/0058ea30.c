#include "../types/duel.h"

/* Rigras Leever: asks both players to discard a card, the controller's opponent first */
GAME_FN(0x58ea30, CDECLCALL, uint16_t, Run_RigrasLeever, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t player = effect->player;

    switch (Ask_RunStep) {
    case 0x7f:
        if (PLAYER_OF(1 - player)->hand_count != 0)
            CALL(Question_Discard, 1 - player, 1, 0, 1);
        return 0x7e;
    case 0x80:
        if (PLAYER_OF(player)->hand_count != 0)
            CALL(Question_Discard, player, 1, 0, 0);
        return 0x7f;
    }
    return 0;
}
