#include "../types/duel.h"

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

/* script of the cards that revive a monster for both players */
GAME_FN(0x58b400, CDECLCALL, uint16_t, Run_ReviveForBoth, (Effect *effect)) {
    uint8_t *base = (uint8_t *)effect;
    uint16_t state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
    uint32_t player = ((uint32_t)state >> 8) ^ DUEL.phase.player;
    uint32_t cmd = (uint32_t)state & 0xffu;

    if (effect->negated)
        return 0;

    switch (cmd) {
    case 0x64:
        CALL(Trigger_Release);
        return 0;
    case 0x7e: {
        uint16_t next = (uint16_t)((((uint32_t)state & 0xff00u) + 0x100u) ^ ((uint32_t)state & 0xffu));
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = next;
        return ((next & 0xff00u) < 0x200u) ? 0x7f : 0x64;
    }
    case 0x7f: {
        uint8_t *card = (uint8_t *)guest_frame() + 0xc;
        uint32_t found = CALL(Field_CountFreeZones, player);
        if (found != 0 &&
            ((GAME_VAR(uint8_t, ADDR(Ask_CostStep)) >> (player & 0x1f)) & 1u) != 0 &&
            load16(base + player * 4u + 6u) != 0) {
            uint32_t off = player * 4u + 6u;
            store32(card, load32(base + off));
            found = CALL(Grave_FindCard, player, card);
            if (found != 0) {
                uint16_t kind = (uint16_t)CALL(Card_Kind, load16(base));
                if (kind == KIND_SPEAR_CRETIN) {
                    uint32_t only = CALL(Card_IsSpecialSummonOnly, load32(card) & 0xfff);
                    CALL(Summon_SpecialAsk, player, card, (only != 0) ? 1u : 0u, 0x20u, 0xeu, player);
                } else if (kind == KIND_THE_SHALLOW_GRAVE) {
                    CALL(Summon_Special, player, card, 0u, 1u, 0x20u, 0xeu, player);
                    return 0x7e;
                }
            }
        }
        return 0x7e;
    }
    case 0x80: {
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)(state & 0xffu);

        uint8_t can0 = (uint8_t)CALL(Player_CanSpecialSummon, 0u);
        uint16_t can1 = (uint16_t)CALL(Player_CanSpecialSummon, 1u);

        uint8_t old_byte = GAME_VAR(uint8_t, ADDR(Ask_CostStep));
        uint16_t old_low = Ask_CostStep;
        uint16_t old_high = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));

        uint16_t low = (uint16_t)(
            ((uint16_t)((uint32_t)can0 ^ (uint32_t)old_byte) ^ old_low) |
            (uint16_t)((can1 & 0x7fu) << 1)
        );
        GAME_VAR(uint32_t, ADDR(Ask_CostStep)) = ((uint32_t)old_high << 16) | (uint32_t)low;

        CALL(Trigger_Hold);
        return 0x7f;
    }
    default:
        return 0;
    }
}
