#include "../decomp.h"

GAME_FN(0x5b7b50, CDECLCALL, uint32_t, Cpu_RunMainPhase, (void)) {
    uint32_t idx = GAME_VAR(uint8_t, Duel_Phase) & 1;
    uint32_t flags = idx ? GAME_VAR(uint32_t, 0xa57174) : GAME_VAR(uint32_t, Player_State);

    if ((flags & 0x800000u) != 0)
        return 1;

    uint32_t edx = GAME_VAR(uint32_t, Cpu_MainStep) & 0xff;
    uint32_t fn = ((const uint32_t *)0x5efb50)[edx];
    if (fn == 0)
        return 1;

    if (CALL_CDECL(fn) != 0) {
        GAME_VAR(uint8_t, Cpu_SubStep) = 0;
        GAME_VAR(uint8_t, 0xa579a1) = 0;

        uint8_t low = GAME_VAR(uint8_t, Cpu_MainStep);
        uint8_t x = (uint8_t)((uint8_t)(low + 1) ^ low);
        GAME_VAR(uint8_t, Cpu_MainStep) = (uint8_t)(low ^ x);
    }

    return 0;
}
