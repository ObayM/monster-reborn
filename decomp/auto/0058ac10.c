#include "../types/cursor.h"
#include "../types/events.h"

/* whether the computer plays this player */
#define COMPUTER_PLAYS(player) ((((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3) >> ((player) & 31)) & 1)

/* One step of special summoning a card from the deck, the steps count down from 0x80 */
GAME_FN(0x58ac10, CDECLCALL, uint16_t, Run_SummonFromDeck, (uint8_t *plan)) {
    Effect *effect = (Effect *)plan;

    CALL(Table_GetEntry);

    if (FIELD(uint8_t, effect, 4) & 4)      /* negated */
        return 0;

    uint32_t step = (uint32_t)Ask_RunStep - 0x7b;      /* case 0 is step 0x7b */
    if (step > 5)
        return 0;

    switch (step) {
    case 0: {   /* shuffle the deck */
        uint16_t from = effect->from;
        CALL(Event_Post, (((uint32_t)from << 15) & 0xffff) | EVENT_SHUFFLE_DECK, 0, 0, 0);
        return 100;
    }

    case 1: {   /* summon the card onto the free place */
        uint32_t zone_player = FIELD(uint8_t, effect, 2) & 1;
        uint32_t card = CALL(Table_GetEntry);
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        CALL(Summon_Special, player, card, 1, 0, 0, PLACE_DECK, zone_player);
        return 0x7b;
    }

    case 2:
        return 0x7c;

    case 3: {   /* offer the deck to pick a card from */
        uint32_t kind = CALL(Card_Kind, effect->id);
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        CALL(Selection_Open, player, 6, kind & 0xffff, 0);
        return 0x7d;
    }

    case 4:     /* asked whether to summon at all */
        return Dialog_Answer != 0 ? 0x7e : 0;

    case 5: {   /* check that it can be done and who chooses */
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        if (CALL(Field_CountFreeZones, player) == 0)
            return 0;
        player = FIELD(uint8_t, effect, 2) & 1;
        if (CALL(Player_CanSpecialSummon, player) == 0)
            return 0;
        uint32_t kind = CALL(Card_Kind, effect->id);
        player = FIELD(uint8_t, effect, 2) & 1;
        uint32_t picked = CALL(Selection_Build, player, kind, 0);

        if (picked != 0) {
            uint16_t from = effect->from;
            uint32_t who = (picked & 0xffff0000) | (from & 1);
            if (!COMPUTER_PLAYS(who)) {
                CALL(Dialog_SetText, 0x2f);
                CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
                return 0x7f;
            }

            player = FIELD(uint16_t, effect, 2) & 1;
            uint32_t pick = CALL(Cpu_PickCard, player, effect->id, 0);
            return (int32_t)pick < 0 ? 0 : 0x7d;
        }

        player = FIELD(uint8_t, effect, 2) & 1;
        if (!COMPUTER_PLAYS(player))
            CALL(Dialog_SetText, 0x15);
        return 1;
    }

    default:
        return 0;
    }
}
