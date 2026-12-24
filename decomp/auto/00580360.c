#include "../decomp.h"

/* checks whether a slot's active-entry table contains an invalid entry */
GAME_FN(0x580360, CDECLCALL, uint32_t, CheckSlotEntries_580360, (uint32_t param)) {
    uint32_t a;
    uint32_t i;
    uint32_t count;
    uint32_t v;
    uint32_t w;

    a = *(volatile uint8_t *)(param + 2) & 1u;
    if (CALL_CDECL(0x56a000, a) == 0) {
        return 0;
    }

    a = *(volatile uint8_t *)(param + 2) & 1u;
    if (CALL_CDECL(0x570b40, a) == 0) {
        return 0;
    }

    if ((int32_t)CALL_CDECL(0x5699c0, 0x2e4u) <= 0) {
        return 0;
    }

    a = *(volatile uint8_t *)(param + 2) & 1u;
    count = *(volatile uint8_t *)(0xa55d68u + 0xd44u * a);
    if (count == 0) {
        return 0;
    }

    i = 0;
    for (;;) {
        a = *(volatile uint8_t *)(param + 2) & 1u;
        w = *(volatile uint16_t *)(0xa56434u + 4u * (i + 0x351u * a));
        v = w & 0xfffu;

        if ((CALL_CDECL(0x4025d0, v) & 0xffffu) == 1u) {
            if (CALL_CDECL(0x567a00, v) == 0) {
                return 1;
            }
        }

        i++;
        a = *(volatile uint8_t *)(param + 2) & 1u;
        count = *(volatile uint8_t *)(0xa55d68u + 0xd44u * a);
        if ((int32_t)i >= (int32_t)count) {
            break;
        }
    }

    return 0;
}
