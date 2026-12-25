#include "../types/chain.h"

/* Multiply: its controller special summons a Kuriboh token */
GAME_FN(0x58e2f0, CDECLCALL, uint16_t, Run_Multiply, (Effect *effect)) {
    if (effect->negated) {
        return 0;
    }

    uint32_t player = effect->player;
    if (CALL(Player_CanSpecialSummon, player) == 0) {
        return 0;
    }

    uint8_t step = CHAIN_STATE.run_step;
    if (step == 0x7e) {
        CALL(Trigger_Release);
        return 0;
    }
    if (step == 0x80) {
        CALL(Trigger_Hold);
        return 0x7f;
    }
    if (step != 0x7f) {
        return 0;
    }

    if (CALL(Field_CountFreeZones, player) == 0) {
        return 0x7e;
    }

    Card token;
    token.word = (player << 12) | (CALL(Card_FromKind, KIND_KURIBOH_TOKEN) & 0xfff);
    CALL(Summon_Special, player, &token.word, 1, 1, 1, 0, 0, KIND_KURIBOH_TOKEN);
    return 0x7f;
}
