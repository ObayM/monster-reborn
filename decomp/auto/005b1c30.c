#include "../types/chain.h"

/* 1 when a monster destroyed in battle this turn is worth bringing back with Time Machine */
GAME_FN(0x5b1c30, CDECLCALL, uint32_t, Cpu_WantsTimeMachine, (uint8_t *p))
{
    for (uint32_t i = 0; i < CHAIN_STATE.trigger_count; i++) {
        if (CHAIN_STATE.trigger_kinds[i] != TRIGGER_DESTROYED_IN_BATTLE) continue;

        uint32_t loc = CALL(Card_FindLocation, CHAIN_STATE.trigger_places[i] & 0xff);
        if (loc == 0x1000) continue;

        Place *card = (Place *)CALL(Card_At, loc & 0xff, (loc >> 8) & 0xff, loc >> 16);

        if (((CHAIN_STATE.trigger_places[i] >> 8) & 1) == (p[2] & 1)) {
            if ((uint16_t)CALL(Card_Level, card->card.id) > 4) return 1;
        }

        uint16_t kind = (uint16_t)CALL(Card_Kind, card->card.id);
        if ((kind == KIND_SANGAN || kind == KIND_WITCH_OF_THE_BLACK_FOREST) && card->card.owner == (p[2] & 1))
            return 1;
    }
    return 0;
}
