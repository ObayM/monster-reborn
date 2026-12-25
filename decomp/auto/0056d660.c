#include "../decomp.h"

/* counts entries of the given card setup whose card id matches the target */
GAME_FN(0x56d660, CDECLCALL, int32_t, sub_56d660, (uint32_t param_1, int32_t param_2, int32_t param_3)) {
    uint32_t a = param_1 & 1;
    uint32_t stride = 0x90u * (uint32_t)param_2 + 0xd44u * a;
    uint16_t target = (uint16_t)param_3;
    int32_t matches = 0;

    if (*(uint16_t *)(uintptr_t)(Place_LinkCount + stride) == 0)
        return 0;

    int32_t i = 0;
    do {
        uint8_t *entry = (uint8_t *)(uintptr_t)(Place_LinkKind + stride + 2u * (uint32_t)i);
        uint8_t kind = (uint8_t)(*entry & 0x0f);
        uint16_t w = *(uint16_t *)(entry - 0x40);
        if (kind == 1 || kind == 2 || kind == 6 || kind == 7 || kind == 8) {
            uint32_t idx = *(uint16_t *)(uintptr_t)(Place_Card
                + 0x90u * (uint32_t)((w >> 8) & 0xff)
                + 0xd44u * (uint32_t)(w & 1));
            idx &= 0xfff;
            uint32_t id = CALL(Card_Kind, idx);
            if ((uint16_t)id == target)
                matches++;
        }
        i++;
    } while (i < (int32_t)*(uint16_t *)(uintptr_t)(Place_LinkCount + stride));

    return matches;
}
