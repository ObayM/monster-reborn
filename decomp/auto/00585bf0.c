#include "../types/duel.h"

/* Dark Magician Knight's effect: destroys the face up monster it targeted if it is a Warrior */
GAME_FN(0x585bf0, CDECLCALL, uint16_t, Run_DarkMagicianKnight, (uint32_t param)) {
    if (((Effect *)(uintptr_t)param)->negated)
        return 0;
    Effect *cause = (Effect *)(uintptr_t)param;
    if (CALL(Effect_TargetIsThere, cause, 0, &param) != 0) {
        uint32_t spot = param;
        uint32_t player = spot & 0xffu;
        uint32_t place = (spot >> 8) & 0xffu;
        uint32_t offset = place * 0x90u + (player & 1u) * 0xd44u;
        if ((*(const uint32_t *)(uintptr_t)(ADDR(Place_Card) + offset) & 0xfffu) != 0 &&
            (*(const uint8_t *)(uintptr_t)(ADDR(Place_Flags) + offset) & 2u) != 0) {
            if ((uint16_t)CALL(Monster_Race, player, place) == 1u)
                CALL(Place_DestroyBy, cause, player, place);
        }
    }
    return 0;
}
