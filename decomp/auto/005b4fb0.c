#include "../decomp.h"

/* checks a card/selection record by resolving its 16-bit id and testing the resulting count */
GAME_FN(0x5b4fb0, CDECLCALL, uint32_t, Selection_Check, (const uint8_t *param_1)) {
    uint32_t id = (uint32_t)*(const uint16_t *)(param_1 + 0);
    uint32_t card = CALL(Card_GetId, id, 0);
    uint32_t flag = (uint32_t)param_1[2] & 1;
    uint32_t result = CALL(Selection_Build, flag, card, 0);
    return (int32_t)result > 0 ? 1u : 0u;
}
