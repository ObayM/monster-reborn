#include "../decomp.h"

/* forwards drawing parameters to a virtual method with a replicated color byte and complementary alpha */
GAME_FN(0x45b2a0, THISCALL, uint32_t, Holder_DrawLevel24, (uint32_t *self, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5)) {
    uint32_t color = ((param_5 << 8) | param_5) << 8 | param_5;
    uint32_t alpha = 0xffffffu - color;
    uint32_t fn = *(uint32_t *)(*(uint32_t *)self + 0x24);

    return CALL_THIS(fn, self, param_2, param_3, param_4, alpha, color, 0, 0, 0);
}
