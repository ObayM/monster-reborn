#include "../decomp.h"

/* appends a card entry to a per-side buffer, skipping ids 0x780-0x783; type 2 entries go to 0x568d10 instead */
GAME_FN(0x56cef0, CDECLCALL, void, sub_56cef0, (uint32_t side, uint32_t *entry)) {
    uint32_t idx = side & 1;
    uint16_t *counter = (uint16_t *)(0xa55d68 + idx * 0x351 * 4);
    uint32_t cnt = *(uint8_t *)counter;
    uint32_t *slot = (uint32_t *)(0xa56434 + (cnt + idx * 0x351) * 4);
    uint32_t v = *entry;
    uint16_t id, t;

    if ((v & 0xfff) == 0) return;
    id = (uint16_t)CALL_CDECL(0x4022e0, (uint32_t)((uint16_t)v & 0xfff));
    if (id >= 0x780) {
        id = (uint16_t)CALL_CDECL(0x4022e0, (uint32_t)((uint16_t)*(uint16_t *)entry & 0xfff));
        if (id <= 0x783) return;
    }
    t = (uint16_t)CALL_CDECL(0x402740, (uint32_t)(*(uint16_t *)entry & 0xfff));
    if (t == 2) {
        CALL_CDECL(0x568d10, (*entry >> 12) & 1, entry);
        return;
    }
    CALL_CDECL(0x5675c0, slot, entry);
    {
        uint32_t a = *counter;
        uint32_t c = (a + 1) ^ a;
        c &= 0xff;
        *counter = (uint16_t)(c ^ a);
    }
}
