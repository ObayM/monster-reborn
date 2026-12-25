#include "../decomp.h"

/* checks a flag word and a per-index table entry to decide whether the object is enabled */
GAME_FN(0x582d30, CDECLCALL, uint32_t, sub_582d30, (uint8_t *ptr)) {
    uint16_t flags = *(uint16_t *)(ptr + 2);
    if ((flags & 0x3000u) == 0x1000u) {
        uint32_t idx = ((flags >> 14) & 1u) ^ (flags & 1u);
        if (*(uint8_t *)(Player_DeckCount + idx * 0xd44u) == 0) {
            return 0;
        }
    }
    return 1;
}
