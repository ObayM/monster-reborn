#include "../decomp.h"

/* returns true only if both game-state queries for selector 0 and 1 succeed */
GAME_FN(0x581330, CDECLCALL, uint32_t, sub_581330, (uint8_t *param)) {
    uint32_t selector = *(uint8_t *)(param + 2) & 1;
    if (CALL_CDECL(0x56a290, selector, 0xffffffffu) == 0)
        return 0;
    selector = *(uint8_t *)(param + 2) & 1;
    return CALL_CDECL(0x56a290, 1u - selector, 0xffffffffu) != 0;
}
