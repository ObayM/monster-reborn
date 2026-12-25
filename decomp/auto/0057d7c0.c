#include "../decomp.h"

/* checks a card id and, for a few known ids, triggers a board effect based on the card's low flag byte */
GAME_FN(0x57d7c0, CDECLCALL, uint32_t, sub_57d7c0, (uint8_t *param)) {
    uint32_t id = CALL(Card_Kind, (uint32_t)*(uint16_t *)param);
    id &= 0xffff;
    if ((uint32_t)(id - 0x3ff) > 0x31) {
        return 1;
    }
    uint32_t effect;
    switch (id) {
    case 0x3ff:
    case 0x405:
        effect = 1;
        break;
    case 0x42b:
        effect = 5;
        break;
    case 0x430:
        effect = 2;
        break;
    default:
        return 1;
    }
    CALL(Question_DiscardCost, (uint32_t)(param[2] & 1), effect, 0, 0);
    return 1;
}
