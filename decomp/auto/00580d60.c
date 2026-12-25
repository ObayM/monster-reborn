#include "../decomp.h"

GAME_FN(0x580d60, CDECLCALL, uint32_t, CanUse_SoulRelease, (uint8_t *param_1)) {
    uint32_t side;
    uint32_t result;

    side = (uint32_t)(*(volatile uint8_t *)(param_1 + 2) & 1);
    if (CALL(Player_CanBanishGrave, side) == 0) {
        return 0;
    }

    side = (uint32_t)(*(volatile uint8_t *)(param_1 + 2) & 1);
    result = CALL(Player_HasMark, side, 0x60f);
    if (result != 0) {
        side = (uint32_t)(*(volatile uint8_t *)(param_1 + 2) & 1);
        result = CALL(Field_CountMonsters, side);
        return ((int32_t)result > 0) ? 1 : 0;
    }

    if ((GAME_VAR(uint32_t, ADDR(Player_GraveCount)) & 0xff) != 0) {
        return 1;
    }

    return (GAME_VAR(uint8_t, 0xa56aae) & 0xff) != 0;
}
