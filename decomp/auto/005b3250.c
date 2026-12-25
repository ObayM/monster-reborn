#include "../decomp.h"

/* takes the spell Magician of Faith is after */
GAME_FN(0x5b3250, CDECLCALL, uint32_t, Cpu_WantsGraverobberFirst, (uint8_t *param_1, uint8_t *param_2)) {
    if (param_2 == NULL) {
        return 0;
    }
    if (((param_1[2] ^ param_2[2]) & 1) == 0) {
        return 0;
    }
    uint32_t id = CALL(Card_Kind, (uint32_t)*(uint16_t *)param_2);
    if ((uint16_t)id != 0x1ab) {
        return 0;
    }
    GAME_VAR(uint16_t, Cpu_GraverobberPick) = (uint16_t)(*(uint16_t *)(param_2 + 6) & 0xfff);
    return 1;
}
