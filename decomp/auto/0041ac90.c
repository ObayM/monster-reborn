#include "../decomp.h"

/* Alpha taken from the blue channel; rect gives the source area, NULL the whole surface */
GAME_FN(0x41ac90, THISCALL, uint32_t, Surface_AlphaFromBlueAt,
        (void *self, uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t mode, uint32_t *rect)) {
    uint32_t fn;
    uint32_t src_left, src_top;

    if (rect == NULL) {
        fn = FIELD(uint32_t, FIELD(uint32_t, self, 0), 0x98);
        return CALL_THIS(fn, self, x, y, width, height, mode, 0u, 0u, 0u, 0u, 0u);
    }

    src_top = rect[1];
    src_left = rect[0];
    fn = FIELD(uint32_t, FIELD(uint32_t, self, 0), 0x98);
    return CALL_THIS(fn, self, x, y, width, height, mode, src_left, src_top, rect, 0u, 0u);
}
