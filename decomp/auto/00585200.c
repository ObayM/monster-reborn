#include "../decomp.h"

/* validates a card slot against a lookup table, then posts an event for the card */
GAME_FN(0x585200, CDECLCALL, uint16_t, Card_CheckAndPost_585200, (uint8_t *base))
{
    uint8_t *card = base;
    uint16_t flags = *(uint16_t *)(card + 2);
    uint32_t bit0 = flags & 1;
    uint32_t sub = (flags >> 1) & 0x1f;
    uint32_t table = *(uint32_t *)(0xa55d74 + sub * 0x90 + bit0 * 0xd44);

    if ((uint16_t)(table & 0xfff) != *(uint16_t *)card)
        return 0;

    if (CALL_CDECL(0x583470, card, 0, &base) == 0)
        return 0;

    uint16_t kind = (uint16_t)CALL_CDECL(0x4022e0, (uint32_t)*(uint16_t *)card);
    uint32_t arg4 = (kind == 0x4dc) ? 6 : 2;
    flags = *(uint16_t *)(card + 2);
    uint32_t code = (((flags >> 1) & 0x1f) << 8) | (flags & 1);
    CALL_CDECL(0x5747e0, flags & 1, code, (uint32_t)(uintptr_t)base, arg4);

    return 0;
}
