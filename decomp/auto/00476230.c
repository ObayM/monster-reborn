#include "../decomp.h"

/* Checks four non-empty sub-buffers and returns the global record's id if it differs from this object's id */
GAME_FN(0x476230, THISCALL, int32_t, SideDeck_GetPointedCard, (uint8_t *self))
{
    uint8_t *holder = (uint8_t *)FIELD(uint32_t, self, 0xc);
    uint32_t *vtbl = (uint32_t *)FIELD(uint32_t, holder, 0x248);
    uint8_t *frame = (uint8_t *)guest_frame();

    CALL_THIS(vtbl[1], holder + 0x248, frame + 0x10, frame + 0x0c);

    uint8_t *g = GAME_VAR(uint8_t *, ADDR(DeckTable_PointedTile));
    uint8_t *p = self + 0x53c;
    for (int i = 0; i < 4; i++, p += 0x10) {
        uint32_t start = FIELD(uint32_t, p, 0);
        if (start == 0)
            continue;

        uint32_t end = FIELD(uint32_t, p, 4);
        if (((end - start) & 0xfffffff0u) == 0)
            continue;
        if (g == 0)
            continue;

        uint32_t own = FIELD(uint32_t, self, 0xb4);
        uint32_t gid = FIELD(uint32_t, g, 0x50);
        if (own != gid)
            return (int32_t)gid;
    }
    return -1;
}
