#include "../types/duel.h"

/* Moves lasting spells tied to the target, or marks them to be destroyed. */
GAME_FN(0x590ba0, CDECLCALL, uint16_t, Run_CollectedPower, (Effect *effect, Effect *cause)) {
    if (effect->negated) return 0;
    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0) return 0;

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t serial = TARGET_SERIAL(target);
    uint32_t spot = TARGET_PLAYER(target) | (TARGET_PLACE(target) << 4);
    uint8_t selector = Ask_RunStep;

    if (selector == 0x7e) {
        uint32_t combined = ((uint32_t)effect->targets[2] << 16) | effect->targets[1];
        CALL(Field_DestroyBy, effect, combined);
        CALL(Trigger_Release);
        return 0;
    }
    if (selector == 0x7f) {
        for (uint32_t player = 0; player < 2; player++) {
            uint32_t side = DUEL.phase.player ^ player;
            for (uint32_t j = 5; j < 10; j++) {
                Place *place = PLACE_OF(side, j);
                uint32_t kind = place->card.id;
                if (kind == 0) continue;
                if (CALL(Card_IsLasting, side, j, kind) == 0) continue;
                if ((int32_t)CALL(Place_FindLink, spot, serial, side, j) >= 0) continue;
                if (CALL(Place_EquipFits, side, j, spot, serial) == 0) {
                    effect->targets[1 + side] |= (uint16_t)(1u << j);
                } else if (!place->in_use) {
                    CALL(Place_MoveLinkTo, TABLE_SPOT(side, j), target);
                    return 0x7f;
                } else if (side == cause->player && j == cause->place) {
                    cause->targets[0] = effect->targets[0];
                }
            }
        }
        return 0x7e;
    }
    if (selector == 0x80) {
        effect->targets[1] = 0;
        effect->targets[2] = 0;
        CALL(Trigger_Hold);
        return 0x7f;
    }
    return 0;
}
