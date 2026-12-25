#include "../decomp.h"

/* stub returning 1, pops 3 stack arguments */
GAME_FN(0x496900, STDCALL, uint32_t, Drawable_ReturnOne, (uint32_t a, uint32_t b, uint32_t c)) {
    (void)a; (void)b; (void)c;
    return 1;
}
