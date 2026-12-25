#include "../decomp.h"

GAME_FN(0x5a0150, CDECLCALL, uint32_t, Menu_ActionsForCard, (uint32_t param_1)) {
    uint32_t mode = GAME_VAR(uint32_t, Cursor_Place);
    uint32_t esi = 0;
    uint32_t eax = mode;

    if (mode > 0xf) {
        return mode & 0xffff0000u;
    }
    switch (mode) {
    case 0:
        if ((uint16_t)param_1 == 0) return param_1;
        return CALL(Monster_GetActions, param_1, GAME_VAR(uint32_t, Cursor_Player), GAME_VAR(uint32_t, Cursor_Index));
    case 5:
        if ((uint16_t)param_1 == 0) return param_1;
        return CALL(Spell_GetActions, param_1, GAME_VAR(uint32_t, Cursor_Player), GAME_VAR(uint32_t, Cursor_Index));
    case 10:
        if ((uint16_t)param_1 == 0) return param_1;
        return CALL(Spell_GetActions, param_1, GAME_VAR(uint32_t, Cursor_Player), 5);
    case 0xb:
        if ((uint16_t)param_1 == 0) return param_1;
        return CALL(Hand_GetActions, param_1, GAME_VAR(uint32_t, Cursor_Player), GAME_VAR(uint32_t, Cursor_Index));
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf: {
        esi = CALL(Menu_CanViewPile, GAME_VAR(uint32_t, Cursor_Player), GAME_VAR(uint32_t, Cursor_Place));
        eax = CALL(Menu_CanUsePile, 0, GAME_VAR(uint32_t, Cursor_Player), GAME_VAR(uint32_t, Cursor_Place));
        esi |= eax;
        eax = GAME_VAR(uint32_t, Duel_Seats) & 1;
        if (GAME_VAR(uint32_t, Cursor_Player) == eax && GAME_VAR(uint32_t, Cursor_Place) == 0xd) {
            if ((uint16_t)esi != 0) {
                esi |= 0x100;
            } else {
                eax = CALL(Pick_IsConfirmed);
                if (eax != 0) {
                    esi |= 0x100;
                }
            }
        }
        return (eax & 0xffff0000u) | (esi & 0xffffu);
    }
    default:
        return 0;
    }
}
