#include "../decomp.h"

/* Handles one command/state-machine step and returns the next state code. */
typedef struct Cmd_585730 {
    uint16_t id;      /* 0x00 */
    uint16_t flags;   /* 0x02 */
    uint8_t  attr;    /* 0x04 */
} Cmd_585730;
_Static_assert(offsetof(Cmd_585730, id) == 0 &&
               offsetof(Cmd_585730, flags) == 2 &&
               offsetof(Cmd_585730, attr) == 4, "Cmd_585730");

GAME_FN(0x585730, CDECLCALL, uint16_t, Run_ThunderDragon, (Cmd_585730 *cmd)) {
    uint32_t state;
    uint32_t idx;

    if ((cmd->attr & 4) != 0)
        return 0;

    state = GAME_VAR(uint8_t, Ask_RunStep);
    idx = state - 100u;
    if (idx > 0x1cu)
        return 0;

    switch (state) {
    case 100: {
        uint16_t w = cmd->flags;
        uint32_t arg = (uint32_t)(uint16_t)((w << 15) | 0x60u);
        CALL(Event_Post, arg, 0, 0, 0);
        return 10;
    }

    case 0x6f: {
        uint32_t bit = (uint32_t)(((uint8_t *)cmd)[2] & 1u);
        CALL(Question_ViewOpponentsDeck, 1u - bit);
        return 100;
    }

    case 0x7d: {
        uint16_t flag = GAME_VAR(uint16_t, Dialog_Answer);
        return (flag != 0) ? 0x7fu : 100u;
    }

    case 0x7e: {
        uint32_t value;
        uint32_t bit;
        int32_t cmp;
        uint32_t field;

        value = CALL(Card_Kind, (uint32_t)cmd->id);

        bit = (uint32_t)(((uint8_t *)cmd)[2] & 1u);
        cmp = (int32_t)CALL(Selection_Build, bit, value, 0);
        if (cmp < 1)
            return 100;

        field = GAME_VAR(uint32_t, Duel_Seats);
        bit = (uint32_t)(((uint8_t *)cmd)[2] & 1u);
        if (((((field >> 1) & 3u) >> bit) & 1u) != 0) {
            GAME_VAR(uint16_t, Dialog_Answer) = 1;
            return 0x7d;
        }

        value = CALL(Card_FromKind, 0x1a8);
        value = CALL(Card_Name, value);

        uint8_t buf[0x100];
        CALL(Format_ExpandString, (uint32_t)buf, 0x1c, value);
        CALL(Dialog_SetText, (uint32_t)buf);
        CALL(Dialog_SetKind, 1, 0);
        return 0x7d;
    }

    case 0x7f: {
        uint32_t bit = (uint32_t)(((uint8_t *)cmd)[2] & 1u);
        uint32_t present = CALL(CardBank_FindAndPost, bit, 0x1a8);

        if (present != 0) {
            uint16_t w = cmd->flags;
            uint32_t table_index = (uint32_t)(w & 1u);
            uint32_t table_value = GAME_VAR(uint8_t, Player_HandCount + table_index * 0xd44u);
            uint32_t arg = ((uint32_t)w << 15) | 0x1fu;
            uint8_t low;
            uint16_t old_word;
            uint16_t new_word;

            CALL(Event_Post, arg, 0x1a8, table_value, 0);

            low = GAME_VAR(uint8_t, Ask_RunStep);
            old_word = GAME_VAR(uint16_t, Ask_RunStep);
            new_word = (uint16_t)((uint16_t)(uint8_t)(~low) ^
                                  (uint16_t)((old_word & 0xff00u) - 1u));
            GAME_VAR(uint16_t, Ask_RunStep) = new_word;

            return ((new_word & 0xff00u) != 0) ? 0x7eu : 100u;
        }
        return 0x6f;
    }

    case 0x80: {
        uint8_t current = GAME_VAR(uint8_t, Ask_RunStep);
        GAME_VAR(uint16_t, Ask_RunStep) = (uint16_t)((2u << 8) | current);
        return 0x7f;
    }

    default:
        return 0;
    }
}
