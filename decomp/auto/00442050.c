#include "../decomp.h"

/* computes a 10-column grid cell's pixel position into an output pair */
typedef struct CoordBase CoordBase;
struct CoordBase {
    uint8_t unknown[0x1c]; /* 0x00 */
    uint32_t x;            /* 0x1c */
    uint32_t y;            /* 0x20 */
};
_Static_assert(offsetof(CoordBase, x) == 0x1c && offsetof(CoordBase, y) == 0x20, "CoordBase");

GAME_FN(0x442050, THISCALL, uint32_t, Grid_ComputePos_442050, (CoordBase *self, uint32_t *out, int32_t index)) {
    int32_t rem = index % 10;
    int32_t quot = index / 10;

    out[0] = ((uint32_t)(rem - 5) << 5) + self->x;
    out[1] = ((uint32_t)quot << 5) + self->y - 0x20u;
    return (uint32_t)out;
}
