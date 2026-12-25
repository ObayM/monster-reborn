#include "../types/duel.h"

/* whether the computer would use Call of the Haunted: only a strong effect monster that beats the opponent's best */
GAME_FN(0x5b55a0, CDECLCALL, uint32_t, Cpu_WantsCallOfTheHaunted, (Effect *effect)) {
    if ((int32_t)CALL(Cpu_PickCard, effect->player, effect->id, 0) < 0)
        return 0;

    uint32_t kind = *(uint32_t *)(uintptr_t)CALL(Table_GetEntry) & 0xfff;
    uint32_t player = effect->player;
    int32_t *out_attack = (int32_t *)((uint8_t *)guest_frame() + 0x10);
    int32_t *out_defense = (int32_t *)((uint8_t *)guest_frame() + 0x8);
    CALL(Field_GetBestStats, 1 - player, (uint32_t)out_attack, (uint32_t)out_defense, 1);

    uint32_t attack = CALL(Card_Attack, kind);
    if ((uint16_t)attack > 0x6a4) {
        int32_t best = *out_attack > *out_defense ? *out_attack : *out_defense;
        if ((int32_t)(CALL(Card_Attack, kind) & 0xffff) >= best)
            return 1;
    }

    if ((uint16_t)CALL(Card_Frame, kind) != 1)
        return 0;
    if (CALL(Card_HasFlipEffect, kind, 0xffffffff) != 0)
        return 0;
    return 1;
}
