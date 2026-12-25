#include "../decomp.h"

GAME_FN(0x41ac90, THISCALL, uint32_t, Surface_AlphaFromBlueAt, (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t *a6)) {
    uint32_t fn;
    uint32_t v0, v1;

    if (a6 == 0) {
        fn = *(uint32_t *)(*(uint32_t *)self + 0x98);
        return CALL_THIS(fn, self, a1, a2, a3, a4, a5, 0u, 0u, 0u, 0u, 0u);
    }

    v1 = a6[1];
    v0 = a6[0];
    fn = *(uint32_t *)(*(uint32_t *)self + 0x98);
    return CALL_THIS(fn, self, a1, a2, a3, a4, a5, v0, v1, a6, 0u, 0u);
}
