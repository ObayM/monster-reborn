#include "../types/duel.h"

/* by spell speed and phase */
GAME_FN(0x57e880, CDECLCALL, uint32_t, Effect_IsRightTime, (Effect *effect, Effect *cause)) {
    uint32_t from = effect->from;
    uint32_t user = ((from >> 14) & 1) ^ (from & 1);    /* the player the effect works for */
    int32_t speed, cause_speed;
    uint32_t kind, phase;

    if (cause != NULL) {
        speed = (int32_t)CALL(Card_SpellSpeed, (uint32_t)effect->id);
        cause_speed = (int32_t)CALL(Card_SpellSpeed, (uint32_t)cause->id);
        if (speed < cause_speed) return 0;
        speed = (int32_t)CALL(Card_SpellSpeed, (uint32_t)effect->id);
        if (speed < 2) return 0;
        if (CALL(Place_IsInChain, from & 1, (from >> 1) & 0x1f) != 0) return 0;
        goto right_time;
    }

    speed = (int32_t)CALL(Card_SpellSpeed, (uint32_t)effect->id);
    if (speed >= 2) goto right_time;

    if ((effect->from & 0xfc0) != 0) {
        if (CALL(Card_IsMonster, (uint32_t)effect->id) == 0) goto wrong_time;
        if (((uint8_t)effect->from & 0x3e) == PLACE_HAND * 2) goto wrong_time;
    }

    kind = CALL(Card_Kind, (uint32_t)effect->id) & 0xffff;
    if ((int32_t)kind > KIND_CURSE_OF_FIEND) {
        if (kind == KIND_INSPECTION) goto right_time;
    } else {
        if (kind == KIND_CURSE_OF_FIEND || kind == KIND_BLAST_JUGGLER || kind == KIND_MILLA_THE_TEMPORAL_MAGICIAN) goto right_time;
    }

    phase = GAME_VAR(uint16_t, ADDR(Duel_Phase));
    if ((phase & 1) != user) goto wrong_time;
    phase &= 0xe;                      /* bits 1 to 3 are the phase, times two */
    if (phase == PHASE_MAIN1 * 2 || phase == PHASE_MAIN2 * 2) goto right_time;

wrong_time:
    if (user != (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) return 0;
    CALL(Hint_Set, 0x16);
    return 0;

right_time:
    /* during a fight only a card set for this moment works */
    if ((GAME_VAR(uint8_t, ADDR(Duel_Flags)) & 1) != 0) {
        if (CALL(Card_CheckIdSet, (uint32_t)effect->id, (from >> 6) & 0x3f) == 0) {
            if (user == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
                CALL(Hint_Set, 0x15);
            }
            return 0;
        }
    }
    return 1;
}
