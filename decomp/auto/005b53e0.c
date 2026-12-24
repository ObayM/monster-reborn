#include "../decomp.h"

/* Checks whether a located card entry meets the highlight/eligibility conditions. */
GAME_FN(0x5b53e0, CDECLCALL, uint32_t, sub_5b53e0, (uint8_t *card)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t r = (int32_t)CALL_CDECL(0x5af5a0,
                                    *(volatile uint8_t *)(card + 2) & 1,
                                    (uint32_t)*(uint16_t *)card, 0u);
    if (r < 0) return 0;

    uint32_t entry = CALL_CDECL(0x40cab0);
    uint32_t skip = 1 - (*(volatile uint8_t *)(card + 2) & 1);
    uint32_t id = *(uint32_t *)entry & 0xfff;

    CALL_CDECL(0x5aff10, skip, (uint32_t)(frame + 0x10), (uint32_t)(frame + 0x8), 1u);

    if ((uint16_t)CALL_CDECL(0x4027b0, id) > 0x6a4) {
        int32_t a = *(int32_t *)(frame + 0x10);
        int32_t b = *(int32_t *)(frame + 0x8);
        int32_t mx = (a > b) ? a : b;
        uint32_t v = CALL_CDECL(0x4027b0, id) & 0xffff;
        if ((int32_t)v > mx) return 1;
    }
    if ((uint16_t)CALL_CDECL(0x402740, id) == 1) {
        if (CALL_CDECL(0x567620, id, 0xffffffffu) == 0) return 1;
    }
    return 0;
}
