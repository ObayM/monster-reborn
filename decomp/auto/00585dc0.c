#include "../decomp.h"

/* processes a 4-byte field record: looks up the card, registers a field/flag, then posts an event */
GAME_FN(0x585dc0, CDECLCALL, uint32_t, Card_ProcessField_585dc0, (uint8_t *p)) {
    uint32_t w0 = *(uint16_t *)(p + 0);
    uint32_t w1 = *(uint16_t *)(p + 2);

    uint32_t id = CALL_CDECL(0x4022e0, w0, 1);
    CALL_CDECL(0x574900, w1 & 1, (w1 >> 1) & 0x1f, id & 0xffff, 1);

    uint8_t b = *(uint8_t *)(p + 2);
    uint32_t bit0 = b & 1;
    uint32_t a3 = ((uint32_t)(uint8_t)(1 - bit0) << 8) | 0xd;
    uint32_t a2 = ((uint32_t)((*(uint8_t *)(p + 2) >> 1) & 0x1f) << 8) | bit0;

    uint32_t r = CALL_CDECL(0x402460, 0x228, a2, a3);
    uint32_t flag = *(uint8_t *)(p + 2) & 1;
    uint32_t e = CALL_CDECL(0x5747e0, flag, r, a2, a3);
    return e & 0xffff0000u;
}
