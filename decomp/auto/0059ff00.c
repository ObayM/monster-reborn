#include "../decomp.h"

GAME_FN(0x59ff00, CDECLCALL, void, sub_59ff00, (uint32_t param)) {
    uint32_t v = param & 0xffffu;
    if (v >= 5 && v <= 6) {
        uint32_t arg1 = (GAME_VAR(uint16_t, 0xa5780a) & 0x100u) >> 8;
        uint32_t arg2 = GAME_VAR(uint32_t, 0xa5780c) & 0xffu;
        CALL_CDECL(0x575210, arg1, arg2, 0, 0, 1);
    }
    GAME_VAR(uint16_t, 0xa57804) &= 0xfffdu;
}
