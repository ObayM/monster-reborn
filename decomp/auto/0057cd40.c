#include "../decomp.h"

/* checks a state mask and a 16-bit flag pair, then either expands a string and advances the 16-bit state word or reports status */
GAME_FN(0x57cd40, THISCALL, uint32_t, sub_57cd40, (uint32_t self))
{
    uint16_t *param = (uint16_t *)(uintptr_t)ORIG_STACK(uint32_t, 0x104);
    uint32_t v;

    if ((param[1] & 0x3000u) != 0x1000u)
        return 1;

    v = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u;
    if (((v >> (param[1] & 1u)) & 1u) != 0)
        return 1;

    {
        uint32_t hi = ((uint32_t)GAME_VAR(uint16_t, Ask_CostStep) >> 8) & 0xffu;

        if (hi == 0) {
            uint8_t *buf = (uint8_t *)guest_frame();
            uint32_t id = (self & 0xffff0000u) | (uint32_t)(uint16_t)param[0];
            uint32_t r = CALL(Card_Name, id);

            CALL(Format_ExpandString, (uint32_t)(uintptr_t)buf, 0xfa, r);
            CALL(Dialog_SetText, (uint32_t)(uintptr_t)buf);
            CALL(Dialog_SetKind, 1, 0);
            {
                uint32_t w = (uint32_t)GAME_VAR(uint16_t, Ask_CostStep);
                GAME_VAR(uint16_t, Ask_CostStep) =
                    (uint16_t)((((w & 0xff00u) + 0x100u) ^ (w & 0xffu)) & 0xffffu);
            }
            return 0;
        }

        if (hi == 1)
            return (GAME_VAR(uint16_t, Dialog_Answer) != 0) ? 1u : 0xffffffffu;
    }

    return 1;
}
