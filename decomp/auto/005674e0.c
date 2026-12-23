#include "../decomp.h"

/* checks whether two card IDs belong to the same compatibility group */
GAME_FN(0x5674e0, CDECLCALL, uint32_t, Card_Compatible_5674e0, (uint32_t a, uint32_t b)) {
    uint16_t x = (uint16_t)CALL_CDECL(0x4022e0, a);
    uint16_t y = (uint16_t)CALL_CDECL(0x4022e0, b);

    if (x >= 0x7d0) x = (uint16_t)(x - 2000);
    if (y >= 0x7d0) y = (uint16_t)(y - 2000);

    if (x == y) return 1;

    if (x == 0x22 || x == 0x4ba) return (y == 0x22 || y == 0x4ba) ? 1 : 0;
    if (x == 0x39 || x == 0x76d) return (y == 0x39 || y == 0x76d) ? 1 : 0;
    if (x == 0x3d || x == 0x4e1) return (y == 0x3d || y == 0x4e1) ? 1 : 0;
    if (x == 0x3eb || x == 0x40a) return (y == 0x3eb || y == 0x40a) ? 1 : 0;
    if (x == 0x4dd || x == 0x76e) return (y == 0x4dd || y == 0x76e) ? 1 : 0;

    return 0;
}
