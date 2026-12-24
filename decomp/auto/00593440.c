#include "../decomp.h"

/* two-phase state machine: phase 0 validates/initialises a target then advances state;
   phase 1 tries to locate/match it and rolls state back when the game wants a retry */
GAME_FN(0x593440, CDECLCALL, uint32_t, sub_593440, (uint32_t param1, uint32_t param2)) {
    uint8_t state = GAME_VAR(uint8_t, 0xa55c8e);

    if (state == 0) {
        uint16_t *flags = (uint16_t *)((uint8_t *)(uintptr_t)param1 + 4);
        *flags = (uint16_t)(*flags & 0x1fff);
        if (CALL_CDECL(0x59dca0, param1) == 0)
            return 1;
        CALL_CDECL(0x592bb0, param1, param2);
        state = GAME_VAR(uint8_t, 0xa55c8e);
        uint8_t cl = (uint8_t)((uint8_t)(state + 1) ^ state);
        GAME_VAR(uint16_t, 0xa55c8e) ^= (uint16_t)cl;
        return 0;
    }

    if (state != 1)
        return 1;

    CALL_CDECL(0x5929d0);
    if (CALL_CDECL(0x5beed0) != 0) {
        uint32_t idx = GAME_VAR(uint32_t, 0xa55048);
        if ((int32_t)idx <= 0xa) {
            uint32_t base = GAME_VAR(uint32_t, 0xa5504c);
            uint32_t esi = GAME_VAR(uint32_t, 0xa55044);
            uint32_t edi = base + idx;
            if (CALL_CDECL(0x59dc50, param1, esi, edi) != 0) {
                if (CALL_CDECL(0x592b00, param1, esi, edi) != 0)
                    return 1;
            }
        }
    }

    if (GAME_VAR(uint32_t, 0xa54e54) & 0x102) {
        state = GAME_VAR(uint8_t, 0xa55c8e);
        uint8_t dl = (uint8_t)((uint8_t)(state - 1) ^ state);
        GAME_VAR(uint16_t, 0xa55c8e) ^= (uint16_t)dl;
    }
    return 0;
}
