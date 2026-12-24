#include "../decomp.h"

/* returns a table entry when state is 0x2a..0x2e, otherwise delegates to 0x40caf0 */
GAME_FN(0x43ab40, THISCALL, uint32_t, sub_43ab40, (uint8_t *self, uint32_t index)) {
    int32_t state = *(int32_t *)(self + 0x38);
    if (state > 0x29 && state < 0x2f) {
        uint8_t *table = *(uint8_t **)(self + 0x1ac);
        return *(uint32_t *)(table + index * 4);
    }
    return CALL_CDECL(0x40caf0, index);
}
