#include "../decomp.h"

GAME_FN(0x486d30, CDECLCALL, uint32_t, sub_486d30, (void)) {
    uint8_t *list = (uint8_t *)GAME_VAR(uint32_t, 0x5f3404);
    uint8_t *it = (uint8_t *)*(uint32_t *)(list + 0x08);
    uint8_t *end = (uint8_t *)*(uint32_t *)(list + 0x0c);

    while (it != end) {
        uint32_t obj = *(uint32_t *)(it + 0x04);
        uint32_t *vtbl = *(uint32_t **)obj;
        if ((CALL_THIS(vtbl[1], obj) & 0xff) != 0)
            return 1;
        it += 0x10;
    }
    return 0;
}
