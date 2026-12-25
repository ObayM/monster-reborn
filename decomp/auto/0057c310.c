#include "../decomp.h"

/* checks an indexed table entry and compares a packed field against param_2 fields */
GAME_FN(0x57c310, CDECLCALL, uint32_t, sub_57c310, (uint32_t param_1, uint32_t param_2)) {
    uint32_t esi = (param_2 >> 8) & 0xff;
    uint32_t edi = param_2 & 0xff;
    uint32_t idx, val, w;
    uint8_t *base;

    if (esi < 5 || esi >= 10) return 0;

    idx = 144 * esi + 3396 * (edi & 1);
    base = (uint8_t *)Place_Card;

    if ((*(uint32_t *)(base + idx) & 0xfff) == 0) return 0;
    if (*(uint8_t *)(base + idx + 6) & 2) return 0;

    val = *(uint16_t *)(base + idx) & 0xfff;
    if (CALL(Card_IsMonster, val) != 0) return 0;

    w = *(uint16_t *)(param_1 + 2);
    if (edi != (w & 1)) return 1;
    if (esi == ((w >> 1) & 0x1f)) return 0;
    return 1;
}
