#include "../types/duel.h"

/* the ones that go on the other player's monsters */
GAME_FN(0x5b5a60, CDECLCALL, uint32_t, Cpu_WantsBadEquip, (Effect *effect)) {
    int32_t target = (int32_t)CALL(Cpu_PickEquipTarget, effect, effect->player ^ 1, -1, 0);
    if (target < 0)
        return 0;
    return (int32_t)CALL(Monster_Attack, effect->player ^ 1, target) >= 1300;
}
