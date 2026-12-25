#include "../decomp.h"

/* Scans a list of 0x10-byte entries and returns 1 if any entry's virtual predicate is true */
GAME_FN(0x41f570, CDECLCALL, uint32_t, ChainMarks_IsAnimating, (void)) {
    uint32_t container = (uint32_t)ChainMarks_Instance;
    uint32_t it = *(uint32_t *)(container + 0x8);
    uint32_t end = *(uint32_t *)(container + 0xc);

    if (it != end) {
        do {
            uint32_t obj = *(uint32_t *)(it + 0x4);
            uint32_t vtbl = *(uint32_t *)obj;
            uint8_t result = (uint8_t)CALL_THIS(*(uint32_t *)(vtbl + 0x4), obj);
            if (result != 0) {
                return 1;
            }
            end = *(uint32_t *)(container + 0xc);
            it += 0x10;
        } while (it != end);
    }
    return 0;
}
