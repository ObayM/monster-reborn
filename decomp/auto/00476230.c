#include "../decomp.h"

/* Finds one of 4 16+-byte non-empty sub-buffers whose object id at +0xb4 differs from the global record's id at +0x50; returns that id or -1 */
GAME_FN(0x476230, THISCALL, int32_t, sub_476230, (uint8_t *self))
{
    uint32_t local_8;
    uint32_t local_4;
    uint8_t *holder = (uint8_t *)FIELD(uint32_t, self, 0xc);
    uint32_t *vptr = (uint32_t *)FIELD(uint32_t, holder, 0x248);
    CALL_THIS(vptr[1], holder + 0x248, &local_4, &local_8);

    uint8_t *g = GAME_VAR(uint8_t *, 0x5f3398);
    int i;
    uint8_t *p = self + 0x53c;
    for (i = 0; i < 4; i++, p += 0x10) {
        uint32_t start = FIELD(uint32_t, p, 0);
        if (start == 0) continue;
        uint32_t end = FIELD(uint32_t, p, 4);
        if (((end - start) & 0xfffffff0u) == 0) continue;
        if (g == 0) continue;
        uint32_t own = FIELD(uint32_t, self, 0xb4);
        uint32_t gid = FIELD(uint32_t, g, 0x50);
        if (own == gid) continue;
        return (int32_t)FIELD(uint32_t, g, 0x50);
    }
    return -1;
}
