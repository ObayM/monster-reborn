#include "../decomp.h"

GAME_FN(0x5A6630, CDECLCALL, uint32_t, Standby_GraverobbersRetribution, (uint32_t param_1)) {
    uint32_t g, ebx, ebp, esi, edi, r, scaled, gg, cx;
    uint16_t oldw;
    uint32_t *argslot;

    g = GAME_VAR(uint32_t, Duel_ListState);
    if ((g & 0x7f00u) == 0u) {
        GAME_VAR(uint16_t, Duel_ListState) = (uint16_t)((g & 0x85ffu) | 0x0500u);
        g = GAME_VAR(uint32_t, Duel_ListState);
    }
    if ((g & 0x7f00u) >= 0x0a00u) {
        return 1u;
    }

    ebx = param_1;
    ebp = (ebx & 1u) * 0x0d44u;
    argslot = (uint32_t *)((uint8_t *)guest_frame() + 4);
    *argslot = ebp;

    for (;;) {
        esi = (g >> 8) & 0x7fu;
        edi = (*(const uint32_t *)(0x00A55D74u + ebp + esi * 0x90u)) & 0x0fffu;

        r = CALL(Place_HasActive, ebx, esi, 0x5fdu);
        if (r != 0u) {
            ebp = CALL(Banished_CountMonsters, 1u - ebx, 1u);
            if (ebp != 0u) {
                CALL(Event_ShowEffect, ebx, edi, esi);
                scaled = ebp * 100u;
                CALL(Player_TakeDamage, 1u - ebx, scaled);

                gg = GAME_VAR(uint32_t, Duel_ListState);
                cx = ((((gg & 0xff00u) + 0x100u) ^ gg) & 0x7f00u);
                oldw = GAME_VAR(uint16_t, Duel_ListState);
                GAME_VAR(uint16_t, Duel_ListState) = (uint16_t)(oldw ^ (uint16_t)cx);
                return 0u;
            }
            ebp = *argslot;
        }

        gg = GAME_VAR(uint32_t, Duel_ListState);
        cx = ((((gg & 0xff00u) + 0x100u) ^ gg) & 0x7f00u);
        oldw = GAME_VAR(uint16_t, Duel_ListState);
        GAME_VAR(uint16_t, Duel_ListState) = (uint16_t)(oldw ^ (uint16_t)cx);

        g = GAME_VAR(uint32_t, Duel_ListState);
        if ((g & 0x7f00u) < 0x0a00u) {
            continue;
        }
        return 1u;
    }
}
