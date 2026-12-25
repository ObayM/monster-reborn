#include "../decomp.h"

GAME_FN(0x584660, CDECLCALL, uint32_t, Run_BlackPendant, (uint8_t *param_1, uint32_t param_2)) {
    uint16_t status = *(uint16_t *)(param_1 + 2);

    if ((status & 0x3000) != 0x2000) {
        return CALL(Run_Equip, param_1, param_2);
    }

    uint32_t result = CALL(Player_TakeDamage, 1 - (status & 1), 500);
    return result & 0xffff0000u;
}
