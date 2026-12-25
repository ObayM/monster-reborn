#include "../cards.h"

/* Curse of Fiend: switches every face-down attack position monster on both sides */
GAME_FN(0x589860, CDECLCALL, uint16_t, Run_CurseOfFiend, (Effect *effect)) {
    if (effect->negated)
        return 0;

    for (uint32_t round = 0; round < 2; round++) {
        uint32_t side = round == 0 ? (uint32_t)(FIELD(uint8_t, effect, 2) & 1)
                                   : 1u - (uint32_t)(FIELD(uint8_t, effect, 2) & 1);
        uint32_t base = ADDR(Place_Flags) + (side & 1) * 0xd44;

        for (int32_t slot = 0; slot < 5; slot++) {
            uint8_t *place = (uint8_t *)(uintptr_t)(base + (uint32_t)slot * 0x90);
            if ((*(uint32_t *)(place - 6) & 0xfff) == 0)
                continue;

            uint16_t flags = *(uint16_t *)place;
            uint32_t face_down_attack = ((flags & 1) != 0 && (flags & 2) == 0) ? 1u : 0u;
            if (CALL(Effect_SwitchPosition, effect, side, (uint32_t)slot, face_down_attack, 1) != 0)
                CALL(Place_ChangeFlag, side, (uint32_t)slot, 0x11, 1);
        }
    }
    return 0;
}
