#include "../decomp.h"

GAME_FN(0x570a10, CDECLCALL, uint32_t, Player_CanPayChainEnergy, (uint32_t param_1, uint32_t param_2)) {
    int32_t r = (int32_t)CALL(Card_IsProhibited, param_2, 0xffffffff);
    if (r != 0) {
        return 0;
    }
    int32_t v = (int32_t)CALL(Field_CountActiveBoth, 0x436);
    int32_t limit = v * 500;
    uint32_t idx = (param_1 & 1) * 849;
    int32_t val = (int32_t)(uint32_t)*(uint16_t *)(ADDR(Player_LifePoints) + idx * 4);
    return val > limit ? 1 : 0;
}
