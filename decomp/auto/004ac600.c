#include "../decomp.h"

/* red-black tree iterator operator++ (std::set/map style); node: left 0, parent 4, right 8 */
GAME_FN(0x4ac600, THISCALL, uint32_t, SurfaceSet_IterNext, (uint32_t *self)) {
    uint32_t lockA = 0, lockB = 0;
    uint32_t *node, *p;
    CALL(CritSec_Enter, &lockA);
    node = (uint32_t *)FIELD(uint32_t, self, 0);
    p = (uint32_t *)node[2];
    if (p == GAME_VAR(uint32_t *, ADDR(Surface_RegistryNil))) {
        uint32_t *par = (uint32_t *)node[1];
        if ((uint32_t *)*self == (uint32_t *)par[2]) {
            *self = (uint32_t)par;
            par = (uint32_t *)par[1];
            while ((uint32_t *)*self == (uint32_t *)par[2]) {
                *self = (uint32_t)par;
                par = (uint32_t *)par[1];
            }
        }
        if (((uint32_t *)*self)[2] != (uint32_t)par) {
            *self = (uint32_t)par;
        }
    } else {
        uint32_t *l;
        CALL(CritSec_Enter, &lockB);
        l = (uint32_t *)p[0];
        if (l != GAME_VAR(uint32_t *, ADDR(Surface_RegistryNil))) {
            do {
                p = l;
                l = (uint32_t *)p[0];
            } while (l != GAME_VAR(uint32_t *, ADDR(Surface_RegistryNil)));
        }
        CALL_THIS(AT_CritSec_Leave, &lockB);
        *self = (uint32_t)p;
    }
    return CALL_THIS(AT_CritSec_Leave, &lockA);
}
