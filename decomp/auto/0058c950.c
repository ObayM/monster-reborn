#include "../decomp.h"

/* checks two table entries for a game object and issues two hardware/render calls when both are set */
GAME_FN(0x58c950, CDECLCALL, uint32_t, sub_58c950, (uint8_t *param)) {
    uint32_t slot0 = 0;
    uint32_t slot1 = 0;

    if ((param[4] & 4) != 0) {
        return 0;
    }
    if (CALL_CDECL(0x583470, param, 0, &slot0) == 0) {
        return 0;
    }
    if (CALL_CDECL(0x583470, param, 1, &slot1) == 0) {
        return 0;
    }

    uint32_t lo0 = slot0 & 0xff;
    uint32_t hi0 = (slot0 >> 8) & 0xff;
    uint32_t lo1 = slot1 & 0xff;
    uint32_t hi1 = (slot1 >> 8) & 0xff;

    uint32_t v = CALL_CDECL(0x56f690, lo0, hi0);
    int32_t q = (int32_t)CALL_CDECL(0x5be050, v);

    uint32_t index0 = 144u * hi0 + 3396u * (lo0 & 1u);
    if (((*(uint8_t *)(0xa55d7a + index0)) & 2u) == 0) {
        return 0;
    }

    uint32_t index1 = 144u * hi1 + 3396u * (lo1 & 1u);
    if (((*(uint8_t *)(0xa55d7a + index1)) & 2u) == 0) {
        return 0;
    }

    uint32_t key = (uint32_t)(q / 5) | 0x4000u;
    uint32_t flag = param[2] & 1u;

    (void)CALL_CDECL(0x574810, flag, key, slot0, 0x0cu);
    uint32_t last = CALL_CDECL(0x574810, flag, key, slot1, 0x10cu);
    return last & 0xffff0000u;
}
