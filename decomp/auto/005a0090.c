#include "../decomp.h"

GAME_FN(0x5a0090, CDECLCALL, void, Menu_Refresh, (void)) {
    uint32_t r = CALL(Menu_FillForCursor);
    if (r == 0) {
        GAME_VAR(uint16_t, Menu_State) &= 0xfffe;
        GAME_VAR(uint16_t, Menu_Cursor) &= 0xff00;
        GAME_VAR(uint16_t, Menu_Actions) = 0;
    }
}
