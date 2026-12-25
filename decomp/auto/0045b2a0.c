#include "../decomp.h"

/* forwards drawing parameters to a virtual method with a replicated color byte and complementary alpha */
GAME_FN(0x45b2a0, THISCALL, uint32_t, Holder_DrawLevel24, (uint32_t *self, uint32_t target, uint32_t x, uint32_t y, uint32_t shade)) {
    uint32_t color = ((shade << 8) | shade) << 8 | shade;
    uint32_t alpha = 0xffffffu - color;

    return CALL_THIS(*(uint32_t *)(*(uint32_t *)self + 0x24), self, target, x, y, alpha, color, 0, 0, 0);
}
