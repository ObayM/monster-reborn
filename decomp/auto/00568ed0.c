#include "../decomp.h"

/* looks up a card id in one of two per-player tables and swaps that slot with a random slot */
GAME_FN(0x568ed0, CDECLCALL, void, sub_568ed0, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t idx = param_1 & 1u;
    uint32_t base = 0xd44u * idx; /* 849 entries * 4 bytes */
    uint16_t *hdr = (uint16_t *)(Player_HandCount + base);
    uint16_t *arr = (uint16_t *)(Player_Deck + base);
    uint32_t i = 0;

    if ((*hdr & 0xff00u) == 0)
        return;

    for (;;) {
        uint16_t v = arr[i * 2];
        uint16_t id = (uint16_t)CALL(Card_Kind, (uint32_t)(v & 0xfffu));
        if (id == (uint16_t)param_2)
            break;
        i++;
        uint32_t cnt = (uint32_t)((*hdr >> 8) & 0xffu);
        if (!((int32_t)i < (int32_t)cnt))
            return;
    }

    uint32_t cnt = (uint32_t)((*hdr >> 8) & 0xffu);
    uint32_t p3 = param_3 & 0xffffu;
    uint32_t lim = (p3 < cnt) ? p3 : cnt;
    uint32_t r = CALL(Rand_Range, lim);

    uint32_t c849 = 849u * idx;
    uint32_t a = Player_Deck + (c849 + r) * 4u;
    uint32_t b = Player_Deck + (c849 + i) * 4u;
    CALL(SwapDwords_5675d0, a, b);
}
