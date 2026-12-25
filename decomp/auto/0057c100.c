#include "../decomp.h"

/* validates a 16-bit code against a card/side table entry and returns a flag bit */
GAME_FN(0x57c100, CDECLCALL, uint32_t, sub_57c100, (uint32_t arg1, uint32_t arg2)) {
    uint32_t lo = arg2 & 0xff;
    uint32_t hi = (arg2 >> 8) & 0xff;

    if (hi >= 5) {
        return 0;
    }
    if ((*(uint8_t *)(arg1 + 2) & 1) != lo) {
        return 0;
    }

    uint32_t bit = lo & 1;
    uint32_t off = hi * 0x90 + bit * 0xd44;

    uint32_t id = CALL(Card_FromKind, 0x57d);
    uint32_t entry = *(uint32_t *)(Place_Card + off);
    if ((entry & 0xfff) != (id & 0xffff)) {
        return 0;
    }

    if (CALL(Place_CanBeTargeted, lo, (int32_t)hi) == 0) {
        return 0;
    }

    if ((uint16_t)arg2 == *(uint16_t *)(arg1 + 0x12)) {
        return 0;
    }

    return (*(uint8_t *)(Place_Flags + off) >> 1) & 1;
}
