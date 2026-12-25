#include "../decomp.h"

/* checks whether a card/selection is valid on the current side using several game state queries */
GAME_FN(0x5807f0, CDECLCALL, uint32_t, sub_5807f0, (uint8_t *param_1)) {
    if (CALL(sub_570bb0, param_1[2] & 1) == 0)
        return 0;

    if (CALL(sub_5709d0, param_1[2] & 1, 0x60f) != 0) {
        uint32_t r = CALL(CountActiveSlots_569d50, param_1[2] & 1);
        return (int32_t)r > 0;
    }

    uint32_t id = CALL(Card_GetId, (uint32_t)*(uint16_t *)param_1, 0);
    uint32_t r = CALL(Selection_Build, param_1[2] & 1, id, 0);
    return (int32_t)r > 0;
}
