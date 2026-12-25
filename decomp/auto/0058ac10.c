#include "../types/cursor.h"
#include "../types/events.h"

/* One step of special summoning a card from the deck; the steps are numbered like card kinds. */
GAME_FN(0x58ac10, CDECLCALL, uint16_t, Run_SummonFromDeck, (uint8_t *plan)) {
    uint32_t step, player, result, kind, picked, who, bit, event, card, word, pick;

    CALL(Table_GetEntry);

    if (FIELD(uint8_t, plan, 4) & 4) return 0;

    step = (uint32_t)Ask_RunStep - KIND_ANCIENT_GEAR_GADJILTRON_CHIMERA;
    if (step > 5) return 0;

    switch (step) {
    case 0:     /* Ancient Gear Gadjiltron Chimera: shuffle the deck */
        word = FIELD(uint16_t, plan, 2);
        event = (((uint32_t)word << 15) & 0xffff) | EVENT_SHUFFLE_DECK;
        CALL(Event_Post, event, 0, 0, 0);
        return 100;

    case 1:     /* Faith Bird: summon it onto the free place */
        bit = (uint32_t)(FIELD(uint8_t, plan, 2) & 1);
        result = CALL(Table_GetEntry);
        player = (uint32_t)(FIELD(uint8_t, plan, 2) & 1);
        CALL(Summon_Special, player, result, 1, 0, 0, KIND_CYBER_DINOSAUR, bit);
        return KIND_ANCIENT_GEAR_GADJILTRON_CHIMERA;

    case 2:     /* Orion the Battle King: Faith Bird goes first */
        return KIND_FAITH_BIRD;

    case 3:     /* Ansatsu: offer the deck to pick a card from */
        card = FIELD(uint16_t, plan, 0);
        result = CALL(Card_Kind, (uint32_t)card);
        player = (uint32_t)(FIELD(uint8_t, plan, 2) & 1);
        CALL(Selection_Open, player, 6, result & 0xffff, 0);
        return KIND_ORION_THE_BATTLE_KING;

    case 4:     /* King of the Beasts: wait for the pick */
        return Dialog_Answer != 0 ? KIND_ANSATSU : 0;

    case 5:     /* King of the Beasts: choose which copy to summon */
        player = (uint32_t)(FIELD(uint8_t, plan, 2) & 1);
        if (CALL(Field_CountFreeZones, player) == 0) return 0;
        player = (uint32_t)(FIELD(uint8_t, plan, 2) & 1);
        if (CALL(Player_CanSpecialSummon, player) == 0) return 0;
        card = FIELD(uint16_t, plan, 0);
        kind = CALL(Card_Kind, (uint32_t)card);
        player = (uint32_t)(FIELD(uint8_t, plan, 2) & 1);
        picked = CALL(Selection_Build, player, kind, 0);

        if (picked != 0) {
            word = FIELD(uint16_t, plan, 2);
            who = (picked & 0xffff0000) | (uint32_t)(word & 1);
            bit = ((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3) >> (who & 31) & 1;
            if (bit == 0) {
                CALL(Dialog_SetText, KIND_SANGAN);
                CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
                return KIND_KING_OF_THE_BEASTS;
            }

            player = (uint32_t)(FIELD(uint16_t, plan, 2) & 1);
            card = FIELD(uint16_t, plan, 0);
            pick = CALL(Cpu_PickCard, player, (uint32_t)card, 0);
            return (int32_t)pick < 0 ? 0 : KIND_ORION_THE_BATTLE_KING;
        }

        player = (uint32_t)(FIELD(uint8_t, plan, 2) & 1);
        bit = ((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3) >> (player & 31) & 1;
        if (bit == 0) CALL(Dialog_SetText, KIND_SUMMONED_SKULL);
        return 1;

    default:
        return 0;
    }
}
