#include "../decomp.h"

GAME_FN(0x59ff00, CDECLCALL, void, Menu_DoSwitchPosition, (uint32_t param)) {
    uint32_t v = param & 0xffffu;
    if (v >= 5 && v <= 6) {
        uint32_t arg1 = (GAME_VAR(uint16_t, Menu_Place) & 0x100u) >> 8;
        uint32_t arg2 = GAME_VAR(uint32_t, Menu_Index) & 0xffu;
        CALL(Monster_SwitchPosition, arg1, arg2, 0, 0, 1);
    }
    GAME_VAR(uint16_t, Menu_State) &= 0xfffdu;
}
