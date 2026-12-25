#include "../decomp.h"

/* validates a card against a lookup table and conditionally triggers a stage action */
GAME_FN(0x5842e0, CDECLCALL, uint32_t, sub_5842e0, (uint16_t *param_1)) {
    uint32_t id = param_1[0];
    uint32_t r = CALL(Card_Kind, id);
    if ((uint16_t)r == 0x415) {
        uint32_t flags = param_1[1];
        uint32_t bit = flags & 1;
        uint32_t idx = (flags >> 1) & 0x1f;
        uint32_t v = ((uint32_t *)0x00a55d74)[idx * 0x24 + bit * 0x351];
        if ((uint16_t)(v & 0xfff) != param_1[0]) {
            return 0;
        }
    }
    {
        uint32_t flags = param_1[1];
        if ((flags & 0x3000) == 0x1000) {
            uint32_t r2 = CALL(Question_DiscardRandom, 1 - (flags & 1), 1, 1);
            return r2 & 0xffff0000u;
        }
    }
    return 0;
}
