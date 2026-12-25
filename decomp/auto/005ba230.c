#include "../decomp.h"

/* posts one or all entries from a count-delimited array as events */
GAME_FN(0x5ba230, CDECLCALL, uint32_t, sub_5ba230, (uint32_t param_1, uint32_t param_2)) {
    uint8_t *base = (uint8_t *)param_1;

    if (param_2 != 0) {
        uint16_t count = *(uint16_t *)(base + 0x140);
        uint32_t n = (uint32_t)count;
        uint32_t scaled = n * 5u;
        uint16_t w = *(uint16_t *)(base + (int32_t)(scaled * 4u) - 0x12);
        uint32_t packed = (scaled & 0xFFFF0000u) | (uint32_t)w;
        uint32_t p1 = (packed << 15) | 0xbu;
        uint32_t p2 = ((((uint32_t)w & 0xffu) >> 1) & 0x1fu);
        return CALL(Event_Post_5b9170, p1, p2, n, 0u);
    } else {
        uint32_t i = 0;
        uint32_t prev_eax = 0;
        uint32_t off = 2u;

        if (*(uint16_t *)(base + 0x140) != 0) {
            do {
                uint16_t w = *(uint16_t *)(base + off);
                uint32_t packed = (prev_eax & 0xFFFF0000u) | (uint32_t)w;
                uint32_t p1 = (packed << 15) | 0xau;
                uint32_t p2 = ((((uint32_t)w & 0xffu) >> 1) & 0x1fu);

                prev_eax = CALL(Event_Post_5b9170, p1, p2, i + 1u, 0u);

                {
                    uint32_t count = *(uint16_t *)(base + 0x140);
                    i++;
                    off += 0x14u;
                    if ((int32_t)i >= (int32_t)count)
                        break;
                }
            } while (1);
        }
        return prev_eax;
    }
}
