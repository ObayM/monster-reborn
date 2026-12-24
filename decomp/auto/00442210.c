#include "../decomp.h"

/* checks whether a field at offset 0x190 is at least 16 */
GAME_FN(0x442210, THISCALL, uint32_t, sub_442210_IsFieldAtLeast16, (uint8_t *self)) {
    return (FIELD(int32_t, self, 0x190) >= 0x10) ? 1u : 0u;
}
