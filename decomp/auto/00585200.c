#include "../decomp.h"

/* validates a card slot against a lookup table, then posts an event for the card */
GAME_FN(0x585200, CDECLCALL, uint32_t, Card_CheckAndPost_585200, (uint8_t *base))
{
    uint32_t *arg_slot = (uint32_t *)((uint8_t *)guest_frame() + 8);
    uint16_t id = *(uint16_t *)(base + 0);
    uint16_t flags = *(uint16_t *)(base + 2);
    uint32_t bit0 = flags & 1;
    uint32_t sub = (flags >> 1) & 0x1f;
    uint32_t table = *(uint32_t *)(0xa55d74 + sub * 0x90 + bit0 * 0xd44);

    if ((uint16_t)(table & 0xfff) != id)
        return 0;

    if (CALL_CDECL(0x583470, base, 0, (uint32_t)(uintptr_t)arg_slot) == 0)
        return 0;

    uint32_t card = CALL_CDECL(0x4022e0, (uint32_t)id);
    uint32_t arg4 = ((uint16_t)card == 0x4dc) ? 6 : 2;
    uint32_t updated = *arg_slot;
    uint32_t arg2 = (((flags >> 1) & 0x1f) << 8) | bit0;
    uint32_t ev = CALL_CDECL(0x5747e0, bit0, arg2, updated, arg4);

    return ev & 0xffff0000u;
}
