#include "../decomp.h"

GAME_FN(0x5807f0, CDECLCALL, uint32_t, CanUse_BanishFromGrave, (uint8_t *param_1)) {
    if (CALL(Player_CanBanishGrave, param_1[2] & 1) == 0)
        return 0;

    if (CALL(Player_HasMark, param_1[2] & 1, 0x60f) != 0) {
        uint32_t r = CALL(Field_CountMonsters, param_1[2] & 1);
        return (int32_t)r > 0;
    }

    uint32_t id = CALL(Card_Kind, (uint32_t)*(uint16_t *)param_1, 0);
    uint32_t r = CALL(Selection_Build, param_1[2] & 1, id, 0);
    return (int32_t)r > 0;
}
