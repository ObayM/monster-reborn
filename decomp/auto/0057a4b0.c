#include "../decomp.h"

/* checks card/state tables and card id, returning whether a lookup for the low bytes is absent */
GAME_FN(0x57a4b0, CDECLCALL, uint32_t, sub_57a4b0, (uint32_t param_1, uint32_t param_2)) {
    uint32_t uVar3 = (param_2 >> 8) & 0xff;
    if (uVar3 > 4) {
        return 0;
    }

    uint32_t uVar2 = param_2 & 1;
    uint32_t off = uVar3 * 0x90 + uVar2 * 0xd44;
    uint8_t *base = (uint8_t *)Place_Card;

    if ((FIELD(uint32_t, base, off) & 0xfff) == 0) {
        return 0;
    }
    if ((FIELD(uint8_t, base, off + 6) & 2) == 0) {
        return 0;
    }
    if (((uint32_t)FIELD(uint8_t, (uint8_t *)param_1, 2) & 1) != (param_2 & 0xff)) {
        return 0;
    }

    uint32_t id = FIELD(uint16_t, base, off) & 0xfff;
    id = CALL(Card_Kind, id) & 0xffff;
    if (id != 0x2da && id != 0x536) {
        return 0;
    }

    uint32_t r = CALL(Table_Lookup_56d560, param_2 & 0xff, uVar3);
    return ((r & 0xffff) == 0xffff) ? 1u : 0u;
}
