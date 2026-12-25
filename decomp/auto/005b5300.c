#include "../types/duel.h"

/* The computer wants Monster Reborn to bring back something strong of its own, or a worthless card. */
GAME_FN(0x5b5300, CDECLCALL, uint32_t, Cpu_WantsMonsterReborn, (Effect *effect)) {
    if ((int32_t)CALL(Cpu_PickCard, effect->player, effect->id, 0) < 0) return 0;
    uint32_t *entry = (uint32_t *)CALL(Table_GetEntry);
    uint32_t id = *entry & 0xfff;
    int32_t best_a, best_b;
    CALL(Field_GetBestStats, 1 - effect->player, &best_a, &best_b, 1);
    if ((uint16_t)CALL(Card_Attack, id) <= 0x6a4 || (int32_t)(CALL(Card_Attack, id) & 0xffff) <= (best_a > best_b ? best_a : best_b)) {
        if ((uint16_t)CALL(Card_Frame, id) != 1 || CALL(Card_HasFlipEffect, id, -1)) return 0;
    }
    return effect->player == (*entry >> 12 & 1) || !CALL(Cpu_IsWorthLosing, id);
}
