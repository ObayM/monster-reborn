#include "../decomp.h"

/* returns a 16-bit status code (0, 0x7e or 0x80) based on global mode flags */
GAME_FN(0x585b10, CDECLCALL, uint16_t, sub_585b10, (uint32_t param_1)) {
    uint32_t bit;
    uint32_t v;

    if ((*(uint8_t *)(param_1 + 4) & 4) != 0) {
        return 0;
    }

    bit = (uint32_t)*(uint16_t *)(param_1 + 2) & 1;
    v = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3;
    if (((v >> bit) & 1) != 0) {
        return 0;
    }

    v = (uint32_t)GAME_VAR(uint8_t, Ask_RunStep);
    if (v == 0x7e) {
        if (GAME_VAR(uint16_t, Dialog_Answer) == 0) {
            return 0;
        }
        if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102) != 0) {
            return 0x80;
        }
        if (CALL(Pick_ClickedOn, 1) == 0) {
            return 0x7e;
        }
        if (CALL(Pick_IsConfirmed) == 0) {
            return 0x7e;
        }
        CALL(Hand_ToDeck, ((uint32_t)*(uint8_t *)(param_1 + 2) & 1),
                   GAME_VAR(uint32_t, Cursor_Index), 0);
        return 0x80;
    }
    if (v == 0x80) {
        if (*(uint8_t *)(Player_HandCount + bit * 0xd44) == 0) {
            return 0;
        }
        CALL(Dialog_SetText, 0x1e);
        CALL(Dialog_SetKind, 1, 0);
        return 0x7e;
    }
    return 0;
}
