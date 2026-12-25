#include "../decomp.h"

GAME_FN(0x5A6760, CDECLCALL, uint32_t, Standby_BurningLand, (uint32_t param_1)) {
    uint32_t g = GAME_VAR(uint32_t, Duel_ListState);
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

        uint32_t result = CALL(Place_HasActive, uVar5, iVar4, 0x51Fu);
        if (result != 0) {
            (void)CALL(Event_ShowEffect, uVar5, uVar3val, iVar4);
            (void)CALL(Player_TakeDamage, param_1, 500);

            g = GAME_VAR(uint32_t, Duel_ListState);
            uint32_t mask = (((g & 0xFF00u) + 0x100u) ^ g) & 0x7F00u;
            GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)mask;
            return 0;
        }

        g = GAME_VAR(uint32_t, Duel_ListState);
        uint32_t mask = (((g & 0xFF00u) + 0x100u) ^ g) & 0x7F00u;
        GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)mask;
        g = GAME_VAR(uint32_t, Duel_ListState);
    } while ((g & 0x7F00u) < 0xA00u);

    return 1;
}
