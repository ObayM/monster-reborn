#include "../types/events.h"

/* Ask_RunStep and Ask_RunCount as one word, the count goes up by 0x100 */
#define RUN_WORD GAME_VAR(uint16_t, ADDR(Ask_RunStep))
/* whether the computer plays this player */
#define COMPUTER_PLAYS(player) ((((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3) >> ((player) & 31)) & 1)
/* targets[0] is the monster to hide, targets[1] and [2] are where the decoys went */
#define TARGET_BYTE(i) (((uint8_t *)effect)[i])

/* Magical Hats: two decoys join a monster from the deck, all face down and shuffled */
GAME_FN(0x587a90, CDECLCALL, uint16_t, Run_MagicalHats, (Effect *effect, uint32_t cause)) {
    if (FIELD(uint8_t, effect, 4) & 4)      /* negated */
        return 0;

    uint16_t word = RUN_WORD;

    uint32_t step = (uint32_t)(word & 0xff) - 0x78;    /* case 0 is step 0x78, the last one 0x80 */
    if (step > 8)
        return 0;

    switch (step) {
    case 0:
        CALL(Event_Post, (uint16_t)(effect->from << 15) | EVENT_SHUFFLE_DECK, 0, 0, 0);
        return 0;

    case 1: {    /* shuffle the three places */
        uint32_t places = (1u << (TARGET_BYTE(0xb) & 31)) | (1u << (TARGET_BYTE(9) & 31)) |
                          (1u << (TARGET_BYTE(7) & 31));
        CALL(Field_ShuffleSetMonsters, effect->from & 1, places);
        return 0x78;
    }

    case 2: {    /* tie both decoys to the card */
        if ((word & 0xff00) < 0x200) {
            uint32_t next = word;
            do {
                CALL(Event_AddLink, effect->from & 1, effect->id,
                     effect->targets[1 + ((next & 0xffff) >> 8)], LINK_MARK);
                uint16_t now = RUN_WORD;
                next = ((now & 0xff00) + 0x100) ^ (now & 0xff);
                RUN_WORD = next;
            } while ((next & 0xff00) < 0x200);
        }
        return 0x79;
    }

    case 3: {    /* put down one decoy */
        if ((word & 0xff00) >= 0x200) {
            CALL(Trigger_Release);
            RUN_WORD &= 0xff;
            return 0x7a;
        }
        uint32_t i = word >> 8;
        uint32_t zone = CALL(Field_FindFreeZone, effect->from & 1);
        uint32_t player = effect->from & 1;
        if (!COMPUTER_PLAYS(player))
            CALL(Selection_FindIndexByNumber, i + 1);
        else
            CALL(Cpu_PickCard, player, effect->id, 0);
        CALL(Event_Post, EVENT_WAIT, 10, 0, 0);
        uint32_t card = CALL(Table_GetEntry);
        CALL(Summon_Special, effect->from & 1, card, 0, 1, 0, PLACE_DECK, effect->from & 1);
        effect->targets[1 + i] = ((zone & 0xff) << 8) | (effect->from & 1);
        uint16_t now = RUN_WORD;
        uint32_t next = ((now & 0xff00) + 0x100) ^ (now & 0xff);
        RUN_WORD = next;
        return 0x7b;
    }

    case 4:      /* turn the monster face down */
        CALL(Trigger_Hold);
        CALL(Monster_TurnFaceDownBy, TARGET_BYTE(6), TARGET_BYTE(7), effect->id);
        RUN_WORD &= 0xff;
        return 0x7b;

    case 5: {    /* pick the decoys */
        uint32_t kind = CALL(Card_Kind, effect->id);
        CALL(Selection_Open, effect->from & 1, 8, kind & 0xffff, 0);
        return 0x7c;
    }

    case 6:
        CALL(Dialog_SetText, 0x20);
        return 0x7d;

    case 7: {    /* wait for the player to click a monster */
        if ((Input_Pressed & 0x102) != 0)
            return 0x80;
        uint32_t clicked = CALL(Pick_ClickedOn, 0xf0);
        uint32_t player = Cursor_Player;
        if (clicked != 0) {
            uint32_t place = Cursor_Index + Cursor_Place;
            uint32_t fits = CALL(Effect_IsTarget, effect, Cursor_Player, place);
            if (fits != 0) {
                uint32_t confirmed = CALL(Pick_IsConfirmed);
                if (confirmed != 0) {
                    CALL(Event_Post, (((uint32_t)effect->from << 15) & 0xffff) | EVENT_LOOK_AT_CARD,
                         Cursor_Player & 0xffff, ((Cursor_Index & 0xff) << 8) | (Cursor_Place & 0xff), 0);
                    effect->targets[0] = ((place & 0xff) << 8) | (player & 0xff);
                    return 0x7e;
                }
            }
        }
        return 0x7f;
    }

    case 8: {
        uint32_t usable = CALL(Effect_CanActivate, effect, cause, 0);
        if (usable != 0) {
            if (!COMPUTER_PLAYS(effect->from & 1)) {
                CALL(Dialog_SetText, 0x7c);
                return 0x7f;
            }
            /* the computer: the first monster from the one under attack on */
            uint32_t place = (Battle_State >> 11) & 7;
            uint32_t fits = CALL(Effect_IsTarget, effect, effect->from & 1, place);
            while (fits == 0) {
                place = (place + 1) % 5;
                fits = CALL(Effect_IsTarget, effect, effect->from & 1, place);
            }
            uint32_t high = (place & 0xff) << 8;
            CALL(Event_Post, ((uint32_t)effect->from << 15) | EVENT_LOOK_AT_CARD, effect->from & 1, high, 0);
            effect->targets[0] = (effect->from & 1) | high;
            return 0x7c;
        }
        return 0;
    }
    }
    return 0;
}
