#include "../decomp.h"

/* checks whether a field at offset 0x178 is at least 16 */
GAME_FN(0x440f70, THISCALL, uint32_t, sub_440f70_IsFieldAtLeast16, (uint8_t *self)) {
    return (FIELD(int32_t, self, 0x178) >= 0x10) ? 1u : 0u;
}
