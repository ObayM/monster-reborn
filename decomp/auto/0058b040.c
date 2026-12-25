#include "../types/events.h"

/* whether the computer plays this player */
#define COMPUTER_PLAYS(player) ((((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3) >> ((player) & 31)) & 1)

/* Giant Germ, Nimble Momonga and Gravekeeper's Spy: a small bonus first, then more of the same card from the deck */
GAME_FN(0x58b040, CDECLCALL, uint16_t, Run_SummonCopies, (Effect *effect)) {
    uint8_t message[256];

    if (FIELD(uint8_t, effect, 4) & 4)      /* negated */
        return 0;

    uint8_t step = Ask_RunStep;
    switch (step) {
    case 0x1a:
    case 0x7e:      /* yes: take the copy out of the deck */
        if (Dialog_Answer != 0) {
            CALL(Deck_GetCard, FIELD(uint16_t, effect, 2) & 1, effect->id, ADDR(Run_Card));
            return 0x7d;
        }
        goto finish;

    case 0x1b:
        goto next_copy;

    case 100:
        CALL(Event_Post, (uint16_t)(FIELD(uint16_t, effect, 2) << 15) | EVENT_SHUFFLE_DECK, 1, 0, 0);
        /* fall through */
    case 99:
        CALL(Trigger_Release);
        return 0;

    case 0x7d: {    /* summon it, each card in its own position */
        uint32_t found = CALL(Card_Kind, effect->id);
        int16_t kind = (int16_t)found;
        if (kind == KIND_GIANT_GERM) {
            uint32_t player = FIELD(uint16_t, effect, 2) & 1;
            CALL(Summon_Special, player, ADDR(Run_Card), 1, 0, 0, PLACE_DECK, player);
            return 0x1b;
        }
        if (kind == KIND_NIMBLE_MOMONGA) {
            uint32_t player = FIELD(uint16_t, effect, 2) & 1;
            CALL(Summon_Special, player, ADDR(Run_Card), 0, 1, 0, PLACE_DECK, player);
            return 0x1b;
        }
        if (kind == KIND_GRAVEKEEPERS_SPY) {
            uint32_t player = FIELD(uint16_t, effect, 2) & 1;
            CALL(Summon_Special, player, ADDR(Run_Card), 0, 1, 0, PLACE_DECK, player);
            return 100;
        }
        return 0x1b;
    }

    case 0x80: {    /* the bonus */
        uint32_t found = CALL(Card_Kind, effect->id);
        int16_t kind = (int16_t)found;
        if (kind == KIND_GIANT_GERM) {
            uint32_t player = FIELD(uint16_t, effect, 2) & 1;
            CALL(Player_TakeDamage, 1 - player, 500);
        } else if (kind == KIND_NIMBLE_MOMONGA) {
            uint32_t player = FIELD(uint16_t, effect, 2) & 1;
            CALL(Player_GainLife, player, 1000);
        }
        return 0x7f;
    }

    case 0x7f:
        break;

    default:
        return 0;
    }

    if (CALL(Field_CountFreeZones, FIELD(uint16_t, effect, 2) & 1) == 0)
        return 0;
    if (CALL(Player_CanSpecialSummon, FIELD(uint16_t, effect, 2) & 1) == 0)
        return 0;
    {
        int player = FIELD(uint16_t, effect, 2) & 1;
        if (!COMPUTER_PLAYS(player)) {
            uint32_t kind = CALL(Card_Kind, effect->id);
            if (CALL(Selection_Build, FIELD(uint16_t, effect, 2) & 1, kind, 0) == 0) {
                CALL(Dialog_SetText, 0x15);
                return 1;
            }
        }
    }
    CALL(Trigger_Hold);

next_copy:
    if (CALL(Field_CountFreeZones, FIELD(uint16_t, effect, 2) & 1) == 0)
        goto finish;
    {
        uint32_t found = CALL(Card_Kind, effect->id);
        if (CALL(Selection_Build, FIELD(uint16_t, effect, 2) & 1, found, 0) == 0)
            goto finish;
        int player = FIELD(uint16_t, effect, 2) & 1;
        if (COMPUTER_PLAYS(player)) {
            Dialog_Answer = 1;
            return 0x7e;
        }

        /* ask with the card's name */
        {
            int16_t kind = (int16_t)CALL(Card_Kind, effect->id);
            uint32_t name;
            uint32_t text;
            if (kind == KIND_GIANT_GERM) {
                name = CALL(Card_Name, effect->id);
                text = 0x35;
            } else if (kind == KIND_NIMBLE_MOMONGA || kind == KIND_GRAVEKEEPERS_SPY) {
                name = CALL(Card_Name, effect->id);
                text = 0x34;
            } else {
                goto ask;
            }
            CALL(Format_ExpandString, message, text, name);
        }
    }

ask:
    CALL(Dialog_SetText, message);
    CALL(Dialog_SetKind, 1, 0);
    return (uint32_t)Ask_RunStep - 1;

finish:
    return (uint32_t)((Ask_RunStep < 100) + 99);
}
