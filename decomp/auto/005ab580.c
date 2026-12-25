#include "../decomp.h"

/* scans a small set of card slots and reports whether special card IDs 0x582 or 0x584 occur */
GAME_FN(0x5ab580, CDECLCALL, uint32_t, sub_5ab580, (uint32_t param_1)) {
    if ((int32_t)CALL(Field_CountActiveBoth, 0x58a) > 0)
        return 0;

    if ((int32_t)CALL(Field_CountTributes, param_1, 0xffffffff) < 2)
        return 0;

    for (uint32_t outer = 0; outer < 2; outer++) {
        uint32_t key = outer ^ param_1;

        for (uint32_t inner = 0, off = 0; off <= 0x240; off += 0x90, inner++) {
            if (CALL(Place_CanTribute, param_1, key, (int32_t)inner) != 0) {
                uint32_t index =
                    *(uint16_t *)(Place_Card + off + (key & 1) * 0xd44) & 0xfff;
                uint32_t id = CALL(Card_Kind, index) & 0xffff;

                if (id == 0x582 || id == 0x584)
                    return 1;
            }
        }
    }

    return 0;
}
