#include "../decomp.h"

/* Attempts to advance the game's rolling state and apply the selected action; returns 0 on success, 1 when saturated. */
GAME_FN(0x5A6760, CDECLCALL, uint32_t, sub_5A6760, (uint32_t param_1)) {
    uint32_t g = GAME_VAR(uint32_t, 0xA57800);
    if ((g & 0x7F00u) >= 0xA00u) {
        return 1;
    }

    do {
        uint32_t uVar3 = (g >> 8) & 0x7Fu;
        uint32_t uVar5 = (uVar3 / 5u) ^ param_1;
        uint32_t iVar4 = (uVar3 % 5u) + 5u;

        uint32_t uVar3val =
            ((const uint32_t *)0xA55D74)[
                iVar4 * 0x24u + (uVar5 & 1u) * 0x351u
            ] & 0xFFFu;

        uint32_t result = CALL_CDECL(0x569790, uVar5, iVar4, 0x51Fu);
        if (result != 0) {
            (void)CALL_CDECL(0x578390, uVar5, uVar3val, iVar4);
            (void)CALL_CDECL(0x5784E0, param_1, 500);

            g = GAME_VAR(uint32_t, 0xA57800);
            uint32_t mask = (((g & 0xFF00u) + 0x100u) ^ g) & 0x7F00u;
            GAME_VAR(uint16_t, 0xA57800) ^= (uint16_t)mask;
            return 0;
        }

        g = GAME_VAR(uint32_t, 0xA57800);
        uint32_t mask = (((g & 0xFF00u) + 0x100u) ^ g) & 0x7F00u;
        GAME_VAR(uint16_t, 0xA57800) ^= (uint16_t)mask;
        g = GAME_VAR(uint32_t, 0xA57800);
    } while ((g & 0x7F00u) < 0xA00u);

    return 1;
}
