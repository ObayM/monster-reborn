#include "../types/duel.h"

/* sends Polymerization or Super Polymerization from the graveyard to the hand */
GAME_FN(0x585350, CDECLCALL, uint32_t, Run_MonsterEye, (Effect *effect)) {
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 8);

    if (CALL(Grave_GetCard, FIELD(uint8_t, effect, 2) & 1, KIND_POLYMERIZATION, slot) == 0 &&
        CALL(Grave_GetCard, FIELD(uint8_t, effect, 2) & 1, KIND_SUPER_POLYMERIZATION, slot) == 0)
        return 0;
    return CALL(Grave_ToHandBy, effect, FIELD(uint8_t, effect, 2) & 1, slot) & 0xffff0000u;
}
