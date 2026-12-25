#include "../decomp.h"

GAME_FN(0x56c9e0, CDECLCALL, void, Grave_BringSerialToTop, (uint32_t param_1, uint32_t param_2)) {
    uint32_t a = param_1 & 1;
    uint32_t baseIdx = a * 0x351;
    uint8_t *countp = (uint8_t *)(ADDR(Player_GraveCount) + baseIdx * 4);

    uint32_t count = *countp;
    int32_t i = (int32_t)count - 1;
    if (i < 0)
        return;

    uint32_t key = param_2 & 0xffff;
    uint32_t *p = (uint32_t *)(ADDR(Player_Grave) + (baseIdx + (uint32_t)i) * 4);

    for (;;) {
        uint32_t v = *p;
        uint32_t field = ((v >> 0x0c) & 1) + (((v >> 0x18) & 0x7f) << 1);
        if (field == key)
            break;

        i--;
        p--;
        if (i < 0)
            return;
    }

    uint32_t *entry = (uint32_t *)(ADDR(Player_Grave) + (baseIdx + (uint32_t)i) * 4);
    uint32_t *last = (uint32_t *)(ADDR(Player_Grave) + (baseIdx + count) * 4);
    CALL(Card_Swap, entry, last);

    uint32_t newCount = *countp;
    int32_t j = i;
    if (j >= (int32_t)newCount)
        return;

    uint32_t *cur = entry;
    do {
        CALL(Card_Copy, cur, cur + 1);
        newCount = *countp;
        j++;
        cur++;
    } while (j < (int32_t)newCount);
}
