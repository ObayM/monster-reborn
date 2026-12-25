#include "../decomp.h"

GAME_FN(0x5a00c0, CDECLCALL, uint32_t, Menu_FillForCursor, (void)) {
    uint32_t mode = Cursor_Place;
    uint16_t r = (uint16_t)CALL(Cursor_GetCard);
    if (mode > 0xf) return 0;
    if (mode == 0 || mode == 5 || mode == 10 || mode == 11) {
        if (r == 0) return 0;
    } else if (mode < 12) {
        return 0;
    }
    Menu_Cursor &= 0xff00;
    uint16_t a = (uint16_t)CALL(Menu_ActionsAtCursor);
    uint8_t c = GAME_VAR(uint8_t, ADDR(Menu_State));
    uint32_t d = ((a != 0) ? 1u : 0u) ^ c;
    Menu_Actions = a;
    d &= 1;
    Menu_State ^= (uint16_t)d;
    return GAME_VAR(uint32_t, ADDR(Menu_State)) & 1;
}
