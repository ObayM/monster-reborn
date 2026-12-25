#include "../decomp.h"

/* checks unit/slot states in two 2x5 tables; returns 1 if any active entry triggers a condition */
GAME_FN(0x581b80, CDECLCALL, uint32_t, sub_581b80, (void)) {
    uint32_t s, i;
    for (s = 0; s < 2; s++) {
        uint32_t base = Place_Flags + (s & 1) * 0xd44;
        for (i = 0; i < 5; i++) {
            uint32_t p = base + i * 0x90;
            if ((*(uint32_t *)(p - 6) & 0xfff) != 0 &&
                (*(uint16_t *)p & 2) == 0 &&
                (*(uint16_t *)p & 1) != 0) {
                return 1;
            }
        }
    }
    for (s = 0; s < 2; s++) {
        uint32_t base = Place_Card + (s & 1) * 0xd44;
        for (i = 0; i < 5; i++) {
            uint32_t p = base + i * 0x90;
            if ((*(uint32_t *)p & 0xfff) != 0 &&
                (*(uint8_t *)(p + 6) & 2) != 0) {
                uint32_t v = *(uint16_t *)p & 0xfff;
                if (CALL(Card_IsEffectMonster, v) != 0)
                    return 1;
            }
        }
    }
    return 0;
}
