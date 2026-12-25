#include "../decomp.h"

GAME_FN(0x5a6cc0, CDECLCALL, uint32_t, Standby_MinorGoblinOfficial, (uint32_t param_1)) {
    uint32_t eax = GAME_VAR(uint32_t, Duel_ListState);
    uint32_t ebx, ebp;

    if ((eax & 0x7f00) >= 0x500) return 1;

    ebx = 1 - param_1;
    ebp = (ebx & 1) * 3396u; /* 0x351 * 4 */

    for (;;) {
        uint32_t esi = ((eax >> 8) & 0x7f) + 5;
        uint32_t edi = GAME_VAR(uint32_t, Place_Card + esi * 144u + ebp) & 0xfff;

        if (CALL(Place_HasActive, ebx, esi, 0x516) != 0) {
            CALL(Event_ShowEffect, ebx, edi, esi);
            CALL(Player_TakeDamage, 1 - ebx, 0x1f4);
            eax = GAME_VAR(uint32_t, Duel_ListState);
            {
                uint32_t ecx = ((((eax & 0xff00) + 0x100) ^ eax) & 0x7f00);
                GAME_VAR(uint16_t, Duel_ListState) =
                    (uint16_t)(GAME_VAR(uint16_t, Duel_ListState) ^ (uint16_t)ecx);
            }
            return 0;
        }

        eax = GAME_VAR(uint32_t, Duel_ListState);
        {
            uint32_t ecx = ((((eax & 0xff00) + 0x100) ^ eax) & 0x7f00);
            GAME_VAR(uint16_t, Duel_ListState) =
                (uint16_t)(GAME_VAR(uint16_t, Duel_ListState) ^ (uint16_t)ecx);
        }
        eax = GAME_VAR(uint32_t, Duel_ListState);
        if ((eax & 0x7f00) >= 0x500) return 1;
    }
}
