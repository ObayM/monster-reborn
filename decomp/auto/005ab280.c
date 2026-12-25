#include "../decomp.h"

/* scans three card ids against two per-side tables and returns whether the running active count is nonzero */
GAME_FN(0x5ab280, CDECLCALL, uint32_t, sub_5ab280, (uint32_t arg)) {
    int32_t count = (int32_t)CALL(Field_CountFreeZones, arg);
    uint32_t ids[3] = {0x172u, 0x173u, 0x174u};
    int32_t n;

    if ((int32_t)CALL(Field_CountActiveBoth, 0x58au) > 0) {
        return 0;
    }

    for (n = 0; n < 3; n++) {
        uint16_t rawId = (uint16_t)ids[n];
        uint32_t cardId = CALL(Card_FromKind, (uint32_t)rawId) & 0xffffu;
        int flag = 0;
        uint32_t baseA = Place_Card + (arg & 1u) * 0xd44u;
        int32_t i;

        for (i = 0; i <= 4; i++) {
            uint32_t v = *(uint32_t *)(baseA + (uint32_t)i * 0x90u) & 0xfffu;
            if (v == cardId) {
                if (CALL(Place_CanTribute, arg, arg, i) != 0) {
                    flag = 1;
                    if (CALL(Zone_IsUsable, arg, i) != 0) {
                        count++;
                    }
                }
            }
        }

        uint32_t baseB = Place_Flags + ((~arg) & 1u) * 0xd44u;
        int matched = 0;

        for (i = 0; i <= 4; i++) {
            uint32_t v = *(uint32_t *)((baseB - 6u) + (uint32_t)i * 0x90u) & 0xfffu;
            if (v == cardId) {
                if (CALL(Place_CanTribute, arg, 1u - arg, i) != 0) {
                    if (*(uint8_t *)(baseB + (uint32_t)i * 0x90u) & 2u) {
                        matched = 1;
                        break;
                    }
                }
            }
        }

        if (!matched && !flag) {
            return 0;
        }
    }

    return count != 0;
}
