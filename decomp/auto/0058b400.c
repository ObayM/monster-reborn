#include "../decomp.h"

static uint16_t load16(const uint8_t *p) {
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static uint32_t load32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static void store32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

/* state-machine handler for commands 0x64/0x7e/0x7f/0x80 */
GAME_FN(0x58b400, CDECLCALL, uint16_t, sub_58b400, (uint8_t *param_1)) {
    uint8_t *base = param_1;
    uint16_t state = GAME_VAR(uint16_t, Ask_RunStep);
    uint32_t idx = ((uint32_t)state >> 8) ^
                   ((uint32_t)GAME_VAR(uint8_t, Duel_Phase) & 1u);
    uint32_t cmd = (uint32_t)state & 0xffu;

    if ((base[4] & 4u) != 0)
        return 0;

    if (cmd == 0x64u) {
        CALL(Trigger_Release);
        return 0;
    }

    if (cmd == 0x7eu) {
        uint16_t v = (uint16_t)((((uint32_t)state & 0xff00u) + 0x100u) ^
                                ((uint32_t)state & 0xffu));
        GAME_VAR(uint16_t, Ask_RunStep) = v;
        return (((v & 0xff00u) < 0x200u) ? 0x7fu : 0x64u);
    }

    if (cmd == 0x7fu) {
        uint8_t *slot = (uint8_t *)guest_frame() + 0xc;
        uint32_t r = CALL(Field_CountFreeZones, idx);

        if (r != 0 &&
            (((uint32_t)GAME_VAR(uint8_t, Ask_CostStep) >> (idx & 0x1fu)) & 1u) != 0 &&
            load16(base + idx * 4u + 6u) != 0) {
            uint32_t off = idx * 4u + 6u;
            store32(slot, load32(base + off));

            r = CALL(Grave_FindCard, idx, slot);
            if (r != 0) {
                int16_t t = (int16_t)CALL(Card_Kind, (uint32_t)load16(base));
                if (t == 0x45c) {
                    uint32_t r2 = CALL(Card_IsSpecialSummonOnly, load32(slot) & 0xfffu);
                    CALL(Summon_SpecialAsk, idx, slot, (r2 != 0) ? 1u : 0u, 0x20u, 0xeu, idx);
                } else if (t == 0x487) {
                    CALL(Summon_Special, idx, slot, 0u, 1u, 0x20u, 0xeu, idx);
                    return 0x7eu;
                }
            }
        }
        return 0x7eu;
    }

    if (cmd == 0x80u) {
        GAME_VAR(uint16_t, Ask_RunStep) = (uint16_t)(state & 0xffu);

        uint8_t b = (uint8_t)CALL(Player_CanSpecialSummon, 0u);
        uint16_t u = (uint16_t)CALL(Player_CanSpecialSummon, 1u);

        uint8_t oldbyte = GAME_VAR(uint8_t, Ask_CostStep);
        uint16_t oldlow = GAME_VAR(uint16_t, Ask_CostStep);
        uint16_t oldhigh = GAME_VAR(uint16_t, Ask_TargetStep);

        uint16_t low = (uint16_t)(
            ((uint16_t)((uint32_t)b ^ (uint32_t)oldbyte) ^ oldlow) |
            (uint16_t)((u & 0x7fu) << 1)
        );
        GAME_VAR(uint32_t, Ask_CostStep) = ((uint32_t)oldhigh << 16) | (uint32_t)low;

        CALL(Trigger_Hold);
        return 0x7fu;
    }

    return 0;
}
