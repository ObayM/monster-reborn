#include "../decomp.h"

/* records a value into the byte buffer at 0x5f3258 and updates the 0x5f3254 state from the tally of the low 2 bits of its entries */
GAME_FN(0x44baf0, CDECLCALL, void, sub_44baf0, (uint32_t param_1)) {
    int32_t local[4];
    int32_t i, diff;
    uint8_t cnt;

    if (CALL_CDECL(0x44b950) == 0) {
        return;
    }
    FIELD(uint8_t, (uint8_t *)0x5f3257, GAME_VAR(uint8_t, 0x5f325b)) = (uint8_t)param_1;
    if ((int32_t)CALL_CDECL(0x44b970) == 0) {
        GAME_VAR(uint32_t, 0x5f3254) = param_1;
        return;
    }
    cnt = GAME_VAR(uint8_t, 0x5f325b);
    local[0] = 0;
    local[1] = 0;
    local[2] = 0;
    local[3] = 0;
    diff = 0;
    if ((int32_t)cnt > 0) {
        i = 0;
        do {
            uint32_t k = GAME_VAR(uint8_t, 0x5f3258 + i) & 3;
            local[k] = local[k] + 1;
            i++;
        } while (i < (int32_t)cnt);
        diff = local[1];
    }
    diff -= local[2];
    switch (diff) {
    case 0:
        if (cnt == 3) GAME_VAR(uint32_t, 0x5f3254) = 3;
        break;
    case 1:
        if (cnt == 3) GAME_VAR(uint32_t, 0x5f3254) = 1;
        break;
    case 2:
        GAME_VAR(uint32_t, 0x5f3254) = 1;
        break;
    case -2:
        GAME_VAR(uint32_t, 0x5f3254) = 2;
        break;
    case -1:
        if (cnt == 3) GAME_VAR(uint32_t, 0x5f3254) = 2;
        break;
    default:
        break;
    }
}
