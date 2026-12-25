#include "../types/duel.h"

/* Kunai with Chain: one step of its questions, turning the picked monster and equipping itself to it. */
GAME_FN(0x58cca0, CDECLCALL, uint16_t, Run_KunaiWithChain, (Effect *effect)) {
    uint16_t flags = FIELD(uint16_t, effect, 0x04);

    if ((flags & 4) != 0) {
        effect->flags = flags | 8;
        return 0;
    }

    uint32_t step = Ask_RunStep;
    if (step != 0x7f) {
        if (step != 0x80) {
            return 0;
        }

        if (effect->targets[2] != 2) {
            uint32_t target_player = FIELD(uint8_t, effect, 0x10);
            uint32_t target_place = FIELD(uint8_t, effect, 0x11);
            uint32_t where = target_place * 0x90u + (target_player & 1u) * 0xd44u;

            if (((FIELD(uint32_t, (uint8_t *)ADDR(Place_Card), where) & 0xfffu) != 0) &&
                ((FIELD(uint8_t, (uint8_t *)ADDR(Place_Flags), where) & 1u) == 0) &&
                ((uint32_t)(FIELD(uint8_t, effect, 0x02) & 1u) != target_player)) {
                CALL(Effect_SwitchPosition, effect, target_player, target_place, 0u, 0u);
            }
        }
        return 0x7f;
    }

    if (effect->targets[2] == 1) {
        effect->flags = flags | 8;
        return 0;
    }

    uint32_t target = CALL(Effect_GetTarget, effect, 0u);
    uint32_t target_player = target & 0xffu;
    uint32_t target_place = (target >> 8) & 0xffu;
    uint32_t where = target_place * 0x90u + (target_player & 1u) * 0xd44u;

    if (((FIELD(uint32_t, (uint8_t *)ADDR(Place_Card), where) & 0xfffu) != 0) &&
        ((FIELD(uint8_t, (uint8_t *)ADDR(Place_Flags), where) & 2u) != 0)) {
        uint32_t from = FIELD(uint8_t, effect, 0x02);
        if ((from & 1u) == target_player) {
            CALL(Place_LinkEquip, from & 1u, TABLE_SPOT(from & 1u, (from >> 1) & 0x1fu), target);
            return 0;
        }
    }

    FIELD(uint8_t, effect, 0x04) = (uint8_t)(FIELD(uint8_t, effect, 0x04) | 8u);
    return 0;
}
