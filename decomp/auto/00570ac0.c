#include "../types/duel.h"

/* Light of Intervention forbids setting monsters */
GAME_FN(0x570ac0, CDECLCALL, uint32_t, Player_CanSetMonster, (uint32_t player)) {
    if (CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION) != 0) {
        return CALL(Player_CanNormalSummon, player);
    }
    return 1;
}
