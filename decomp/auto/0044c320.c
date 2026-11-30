#include "../decomp.h"

/* picks a message id from the score difference between the two sides and the game mode, then passes it to the callee */
GAME_FN(0x44c320, CDECLCALL, uint32_t, sub_44c320_44c320, (void)) {
    uint32_t x = GAME_VAR(uint32_t, 0xa54e5c);
    uint32_t b = x & 1;
    uint32_t a = (~x) & 1;
    int32_t pa = (int32_t)(uint32_t)GAME_VAR(uint16_t, 0xa55d64 + a * 3396);
    int32_t pb = (int32_t)(uint32_t)GAME_VAR(uint16_t, 0xa55d64 + b * 3396);
    int32_t diff = pa - pb;
    uint32_t mode;
    if (diff >= 3000) {
        return CALL_CDECL(0x5c03d0, 0x20000008, 0xf);
    }
    if (diff <= -3000) {
        return CALL_CDECL(0x5c03d0, 0x20000007, 0xf);
    }
    mode = GAME_VAR(uint32_t, 0x5f3294);
    if (mode == 3) {
        return CALL_CDECL(0x5c03d0, 0x20000006, 0xf);
    }
    if (mode == 1) {
        return CALL_CDECL(0x5c03d0, 0x20000005, 0xf);
    }
    return CALL_CDECL(0x5c03d0, 0x20000004, 0xf);
}
