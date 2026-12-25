#include "../decomp.h"

/* computes a scaled size from a nested structure selected by a relative offset */
GAME_FN(0x492400, THISCALL, uint32_t, PcmReader_SecondsToBytes, (void *self, int32_t scale)) {
    uint32_t base = (uint32_t)(uintptr_t)self;
    uint32_t adjusted = base - *(uint32_t *)(uintptr_t)(base - 4);
    uint32_t inner = *(uint32_t *)(uintptr_t)(adjusted - 0x10);
    uint32_t count = *(uint16_t *)(uintptr_t)(inner + 0xc);
    return count * *(uint32_t *)(uintptr_t)(inner + 4) * (uint32_t)scale;
}
