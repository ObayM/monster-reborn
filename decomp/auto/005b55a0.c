#include "../decomp.h"

/* checks a card reference: validates it, and either passes a range test or the busy/flag check */
GAME_FN(0x5b55a0, CDECLCALL, uint32_t, sub_5b55a0, (uint8_t *param)) {
    uint32_t bit1 = *(uint8_t *)(param + 2) & 1;
    uint32_t id = *(uint16_t *)param;
    if ((int32_t)CALL_CDECL(0x5af5a0, bit1, id, 0) < 0)
        return 0;

    uint32_t tbl = CALL_CDECL(0x40cab0);
    uint32_t bit2 = *(uint8_t *)(param + 2) & 1;
    uint32_t idx = *(uint32_t *)tbl & 0xfff;

    int32_t *outA = (int32_t *)((uint8_t *)guest_frame() + 0x10);
    int32_t *outB = (int32_t *)((uint8_t *)guest_frame() + 0x8);
    CALL_CDECL(0x5aff10, 1 - bit2, (uint32_t)outA, (uint32_t)outB, 1);

    uint32_t r = CALL_CDECL(0x4027b0, idx);
    if ((uint16_t)r > 0x6a4) {
        int32_t a = *outA;
        int32_t b = *outB;
        int32_t maxv = (a > b) ? a : b;
        uint32_t r2 = CALL_CDECL(0x4027b0, idx);
        if ((int32_t)(r2 & 0xffff) >= maxv)
            return 1;
    }

    uint32_t r3 = CALL_CDECL(0x402740, idx);
    if ((uint16_t)r3 != 1)
        return 0;

    uint32_t r4 = CALL_CDECL(0x567620, idx, 0xffffffff);
    if (r4 != 0)
        return 0;

    return 1;
}
