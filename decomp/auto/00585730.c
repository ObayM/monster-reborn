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

GAME_FN(0x585730, CDECLCALL, uint16_t, sub_585730, (Cmd_585730 *cmd)) {
    uint32_t state;
    uint32_t idx;

    if ((cmd->attr & 4) != 0)
        return 0;

    state = GAME_VAR(uint8_t, 0xa55c8a);
    idx = state - 100u;
    if (idx > 0x1cu)
        return 0;

    switch (state) {
    case 100: {
        uint16_t w = cmd->flags;
        uint32_t arg = (uint32_t)(uint16_t)((w << 15) | 0x60u);
        CALL_CDECL(0x5b9170, arg, 0, 0, 0);
        return 10;
    }

    case 0x6f: {
        uint32_t bit = (uint32_t)(((uint8_t *)cmd)[2] & 1u);
        CALL_CDECL(0x5bcf20, 1u - bit);
        return 100;
    }

    case 0x7d: {
        uint32_t flag = GAME_VAR(uint32_t, 0xa558b4);
        return (flag != 0) ? 0x7fu : 100u;
    }

    case 0x7e: {
        uint32_t value;
        uint32_t bit;
        int32_t cmp;
        uint32_t field;

        value = CALL_CDECL(0x4022e0, (uint32_t)cmd->id);

        bit = (uint32_t)(((uint8_t *)cmd)[2] & 1u);
        cmp = (int32_t)CALL_CDECL(0x599e30, bit, value, 0);
        if (cmp < 1)
            return 100;

        field = GAME_VAR(uint32_t, 0xa54e5c);
        bit = (uint32_t)(((uint8_t *)cmd)[2] & 1u);
        if (((((field >> 1) & 3u) >> bit) & 1u) != 0) {
            GAME_VAR(uint32_t, 0xa558b4) = 1;
            return 0x7d;
        }

        value = CALL_CDECL(0x402460, 0x1a8);
        value = CALL_CDECL(0x402290, value);

        uint8_t buf[0x100];
        CALL_CDECL(0x5bdf40, (uint32_t)buf, 0x1c, value);
        CALL_CDECL(0x5bf800, (uint32_t)buf);
        CALL_CDECL(0x5bf9a0, 1, 0);
        return 0x7d;
    }

    case 0x7f: {
        uint32_t bit = (uint32_t)(((uint8_t *)cmd)[2] & 1u);
        uint32_t present = CALL_CDECL(0x576050, bit, 0x1a8);

        if (present != 0) {
            uint16_t w = cmd->flags;
            uint32_t table_index = (uint32_t)(w & 1u);
            uint32_t table_value = GAME_VAR(uint8_t, 0xa55d68 + table_index * 0xd44u);
            uint32_t arg = ((uint32_t)w << 15) | 0x1fu;
            uint8_t low;
            uint16_t old_word;
            uint16_t new_word;

            CALL_CDECL(0x5b9170, arg, 0x1a8, table_value, 0);

            low = GAME_VAR(uint8_t, 0xa55c8a);
            old_word = GAME_VAR(uint16_t, 0xa55c8a);
            new_word = (uint16_t)((uint16_t)(uint8_t)(~low) ^
                                  (uint16_t)((old_word & 0xff00u) - 1u));
            GAME_VAR(uint16_t, 0xa55c8a) = new_word;

            return ((new_word & 0xff00u) != 0) ? 0x7eu : 100u;
        }
        return 0x6f;
    }

    case 0x80: {
        uint8_t current = GAME_VAR(uint8_t, 0xa55c8a);
        GAME_VAR(uint16_t, 0xa55c8a) = (uint16_t)((2u << 8) | current);
        return 0x7f;
    }

    default:
        return 0;
    }
}
