#include "../decomp.h"

typedef struct GridObj {
    uint32_t *vtbl;   /* 0x00 */
    uint8_t pad[0x10]; /* 0x04 */
    int32_t width;    /* 0x14 */
    int32_t height;   /* 0x18 */
} GridObj;
_Static_assert(offsetof(GridObj, width) == 0x14 && offsetof(GridObj, height) == 0x18, "GridObj");

/* The alpha byte, or 0 or 0xff by the key color. */
GAME_FN(0x497720, THISCALL, uint32_t, Canvas_GetOpacity, (GridObj *self, int32_t x, int32_t y)) {
    uint32_t vtblFn = *(uint32_t *)((uint8_t *)self->vtbl + 0x8c);
    uint32_t res = CALL_THIS(vtblFn, self);

    if ((uint8_t)res != 0) {
        return CALL(Canvas_GetPixel, self, x, y) >> 0x18;
    }

    if (x < 0 || y < 0 || x >= self->width || y >= self->height) {
        return 0;
    }

    uint32_t cell = CALL(Canvas_GetPixel, self, x, y);
    uint32_t other = CALL(Canvas_GetKeyColor, self);
    return (other != cell) ? 0xff : 0;
}
