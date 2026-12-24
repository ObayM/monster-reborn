#include "../decomp.h"

/* sets two per-thread fields, calls 0x5c3301 with the other arguments, then runs cleanup */
GAME_FN(0x5c6968, CDECLCALL, uint32_t, sub_5c6968,
        (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7)) {
    volatile uint32_t saved_arg2_prev = *(volatile uint32_t *)(a2 - 4u);
    volatile uint32_t saved_6c;
    volatile uint32_t saved_70;
    uint32_t result;
    uint8_t *ptd;

    (void)saved_arg2_prev;

    ptd = (uint8_t *)CALL_CDECL(0x5c6db3);
    saved_6c = FIELD(uint32_t, ptd, 0x6c);

    ptd = (uint8_t *)CALL_CDECL(0x5c6db3);
    saved_70 = FIELD(uint32_t, ptd, 0x70);

    ptd = (uint8_t *)CALL_CDECL(0x5c6db3);
    FIELD(uint32_t, ptd, 0x6c) = a1;

    ptd = (uint8_t *)CALL_CDECL(0x5c6db3);
    FIELD(uint32_t, ptd, 0x70) = a3;

    result = CALL_CDECL(0x5c3301, a2, a4, a5, a6, a7);
    CALL_CDECL(0x5c6a35);

    (void)saved_6c;
    (void)saved_70;
    return result;
}
