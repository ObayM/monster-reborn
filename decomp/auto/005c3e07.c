#include "../decomp.h"

/* CRT float-conversion hook table initializer */
GAME_FN(0x5c3e07, CDECLCALL, void, FloatHooks_Init, (void)) {
    uint32_t v = AT_cfltcvt_5c77ad;
    GAME_VAR(uint32_t, 0x5f0fd4) = AT_CropZeros_5c7457;
    GAME_VAR(uint32_t, 0x5f0fd0) = v;
    GAME_VAR(uint32_t, 0x5f0fd8) = AT_fassign_5c74bd;
    GAME_VAR(uint32_t, 0x5f0fdc) = 0x5c73fd;
    GAME_VAR(uint32_t, 0x5f0fe0) = AT_IsPositive_5c74a5;
    GAME_VAR(uint32_t, 0x5f0fe4) = v;
}
