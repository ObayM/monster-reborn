#include "../decomp.h"

/* copies the selected player's state (index = param & 1, stride 0xd44) into the current-state globals */
GAME_FN(0x5b08e0, CDECLCALL, uint32_t, sub_5b08e0, (uint32_t idx)) {
    uint32_t off = (idx & 1) * 0xd44;
    uint16_t a = GAME_VAR(uint16_t, 0xa55d6e + off);
    uint16_t b = GAME_VAR(uint16_t, 0xa55d70 + off);
    GAME_VAR(uint16_t, 0xa579ae) = a;
    GAME_VAR(uint16_t, 0xa579b0) = b;
    CALL_CDECL(0x5bde10, 0xa579b4, 0xa55d74, 0x2d0);
    return CALL_CDECL(0x5bde10, 0xa57c84, 0xa56ab8, 0x2d0);
}
