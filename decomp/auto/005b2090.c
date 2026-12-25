#include "../decomp.h"

GAME_FN(0x5b2090, CDECLCALL, uint32_t, Cpu_WantsJustDesserts, (uint8_t *param_1)) {
    uint32_t uVar2 = (uint32_t)(param_1[2] & 1);
    uint32_t prod = (uint32_t)CALL(Field_CountMonsters, 1u - uVar2) * 500u;
    uint32_t idx = 849u * (1u - uVar2);
    int32_t limit = (int32_t)*(const uint16_t *)(uintptr_t)(ADDR(Player_LifePoints) + idx * 4u);
    if ((int32_t)prod >= limit) {
        return 1;
    }
    uint32_t c2 = (uint32_t)CALL(Field_CountMonsters, 1u - uVar2);
    return (int32_t)c2 > 1 ? 1u : 0u;
}
