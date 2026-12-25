#include "../decomp.h"

GAME_FN(0x570ac0, CDECLCALL, uint32_t, Player_CanSetMonster, (uint32_t param)) {
    if (CALL(Field_CountActiveBoth, 0x47f) != 0) {
        return CALL(Player_CanNormalSummon, param);
    }
    return 1;
}
