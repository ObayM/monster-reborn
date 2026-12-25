#include "../types/duel.h"

/* only while it's behind on life points, and only if a monster worth doubling is out */
GAME_FN(0x5b5950, CDECLCALL, uint32_t, Cpu_WantsMegamorph, (Effect *effect)) {
    uint32_t player = effect->player;
    if (PLAYER_OF(player)->life >= PLAYER_OF(player ^ 1)->life)
        return 0;

    uint32_t target = CALL(Cpu_PickEquipTarget, effect, effect->player, -1, 0);
    if (CALL(Place_CountLinkedKind, effect->player, target, KIND_MEGAMORPH) != 0)
        target = CALL(Cpu_PickEquipTarget, effect, effect->player, target, 0);
    if ((int32_t)target < 0)
        return 0;

    return (int32_t)CALL(Monster_Attack, effect->player, target) >= 1500;
}
