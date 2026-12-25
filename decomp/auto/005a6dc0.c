#include "../decomp.h"

/* scans side slots for a valid board entry and applies the corresponding move; returns 0 on action, 1 when exhausted */
static void sub_5a6dc0_UpdateCounter(void)
{
    uint32_t g = GAME_VAR(uint32_t, Duel_ListState);
    uint32_t x = g & 0xff00u;
    x += 0x100u;
    x ^= g;
    x &= 0x7f00u;
    uint16_t old = GAME_VAR(uint16_t, Duel_ListState);
    GAME_VAR(uint16_t, Duel_ListState) = (uint16_t)(old ^ (uint16_t)x);
}

GAME_FN(0x5a6dc0, CDECLCALL, uint32_t, Standby_BlastSphere, (uint32_t param_1)) {
    uint32_t side;
    uint32_t sideOffset;
    uint32_t slot;
    uint32_t indexOffset;
    uint32_t value;

    if ((GAME_VAR(uint32_t, Duel_ListState) & 0x7f00u) >= 0x500u)
        return 1u;

    side = 1u - param_1;
    sideOffset = 0xd44u * (side & 1u);

    for (;;) {
        uint32_t counter = GAME_VAR(uint32_t, Duel_ListState);
        slot = ((counter >> 8) & 0x7fu) + 5u;
        indexOffset = sideOffset + 0x90u * slot;
        value = FIELD(uint32_t, (uint8_t *)Place_Card, indexOffset) & 0xfffu;

        if (CALL(Place_HasActive, side, slot, 0x2dfu) != 0u) {
            uint32_t v = CALL(Place_AttachedTo, side, slot) & 0xffffu;
            uint32_t low = v & 0xffu;
            uint32_t high = (v >> 8) & 0xffu;

            if (v != 0xffffu &&
                (FIELD(uint8_t, (uint8_t *)Place_Flags, indexOffset) & 0x3cu) == 0u) {
                uint32_t entry = CALL(Place_FindLink, low, high, side, slot);
                uint32_t flag = low & 1u;
                uint32_t byteIndex = 2u * (entry + 0x48u * high + 0x6a2u * flag);

                if ((FIELD(uint8_t, (uint8_t *)Place_LinkKind, byteIndex) & 0xfu) == 1u) {
                    CALL(Event_ShowEffect, side, value, slot);

                    if (CALL(Monster_IgnoresSpells, low, high) == 0u) {
                        uint32_t extra = CALL(Monster_Attack, low, high);
                        CALL(Place_Destroy, low, high, (uint32_t)(low != side), value);
                        CALL(Player_TakeDamage, 1u - side, extra);
                    } else {
                        CALL(Place_Destroy, side, slot, 0u, value);
                    }

                    sub_5a6dc0_UpdateCounter();
                    return 0u;
                }
            }
        }

        sub_5a6dc0_UpdateCounter();
        if ((GAME_VAR(uint32_t, Duel_ListState) & 0x7f00u) >= 0x500u)
            return 1u;
    }
}
