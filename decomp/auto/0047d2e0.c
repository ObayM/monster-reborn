#include "../decomp.h"

/* Clears a selected slot and dispatches a six-argument virtual callback on the supplied object. */
GAME_FN(0x47d2e0, THISCALL, uint32_t, AlbumCardInfo_DrawFrameRow, (uint8_t *self, uint32_t arg1, uint32_t arg2))
{
    uint32_t slot = 3u;

    uint32_t objA = FIELD(uint32_t, self, 0x230);
    uint32_t vtA = FIELD(uint32_t, objA, 0);
    uint32_t ebx_val = FIELD(uint32_t, FIELD(uint32_t, self, 0x1e8), 0x1c);

    CALL_THIS(FIELD(uint32_t, vtA, 0), objA, &slot);

    uint8_t *objB = self + 0x1e0;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, objB, 0), 8), objB, slot, 0xffffffffu);

    FIELD(uint32_t, FIELD(uint32_t, self, 0x208), slot * 4u) = 0u;

    uint32_t diff = FIELD(uint32_t, self, 0x1c8) - FIELD(uint32_t, self, 0x1b8) - 1u;
    uint32_t vtFinal = FIELD(uint32_t, arg1, 0);
    uint32_t first = FIELD(uint32_t, FIELD(uint32_t, self, 0x240), slot * 8u + 4u);

    return CALL_THIS(FIELD(uint32_t, vtFinal, 0xc), arg1, first, ebx_val, diff, 0u, 0u, 0u);
}
