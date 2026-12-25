#include "../types/cursor.h"
#include "../types/events.h"

/* Thunder Dragon: one step of the state machine that plays out its effect, returns the next step */
typedef struct Cmd_585730 {
    uint16_t id;                    /* 0x00 */
    union {
        uint16_t flags;             /* 0x02  bit 0: the player, the rest goes into the number of the event posted */
        struct {
            uint8_t player;
            uint8_t unknown3;
        };
    };
    uint8_t attr;                   /* 0x04  bit 2: the effect does nothing */
} Cmd_585730;
_Static_assert(offsetof(Cmd_585730, id) == 0 &&
               offsetof(Cmd_585730, flags) == 2 &&
               offsetof(Cmd_585730, attr) == 4, "Cmd_585730");

GAME_FN(0x585730, CDECLCALL, uint16_t, Run_ThunderDragon, (Cmd_585730 *cmd)) {
    if ((cmd->attr & 4) != 0)
        return 0;

    uint32_t state = Ask_RunStep;
    if (state - 0x64 > 0x1c)
        return 0;

    switch (state) {
    case 0x64: {
        uint16_t from = cmd->flags;
        uint32_t number = (uint32_t)(uint16_t)((from << 15) | EVENT_SHUFFLE_DECK);
        CALL(Event_Post, number, 0, 0, 0);
        return 0xa;
    }

    case 0x6f:
        CALL(Question_ViewOpponentsDeck, 1 - (cmd->player & 1));
        return 0x64;

    case 0x7d:
        return Dialog_Answer != 0 ? 0x7f : 0x64;

    case 0x7e: {
        uint32_t kind = CALL(Card_Kind, (uint32_t)cmd->id);
        int32_t count = (int32_t)CALL(Selection_Build, cmd->player & 1, kind, 0);
        if (count < 1)
            return 0x64;

        /* bits 1 and 2 of Duel_Seats say which players the computer plays */
        uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        uint32_t player = cmd->player & 1;
        if (((((seats >> 1) & 3) >> player) & 1) != 0) {
            Dialog_Answer = 1;
            return 0x7d;
        }

        uint32_t card = CALL(Card_FromKind, KIND_THUNDER_DRAGON);
        uint32_t name = CALL(Card_Name, card);
        uint8_t text[0x100];
        CALL(Format_ExpandString, text, 0x1c, name);
        CALL(Dialog_SetText, text);
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        return 0x7d;
    }

    case 0x7f: {
        uint32_t player = cmd->player & 1;
        uint32_t found = CALL(CardBank_FindAndPost, player, KIND_THUNDER_DRAGON);

        if (found != 0) {
            uint16_t from = cmd->flags;
            uint32_t hand_count = GAME_VAR(uint8_t, ADDR(Player_HandCount) + (from & 1) * 0xd44u);
            CALL(Event_Post, ((uint32_t)from << 15) | EVENT_SHOW_HAND_CARD, KIND_THUNDER_DRAGON, hand_count, 0);

            /* the state word: the high byte counts the cards left to show, the low byte flips over */
            uint8_t low = Ask_RunStep;
            uint16_t word = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
            word = (uint16_t)((uint16_t)(uint8_t)(~low) ^ (uint16_t)((word & 0xff00u) - 1u));
            GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = word;
            return (word & 0xff00u) != 0 ? 0x7e : 0x64;
        }
        return 0x6f;
    }

    case 0x80: {
        uint8_t current = Ask_RunStep;
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)((2u << 8) | current);
        return 0x7f;
    }

    default:
        return 0;
    }
}
