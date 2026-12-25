#include "../decomp.h"

/* dispatches through vtable slot 0x4c, 0x10 or 0x20 depending on arg4 and a virtual predicate on arg1 */
GAME_FN(0x41ab90, THISCALL, uint32_t, Surface_DrawFaded, (void **self, void **a1, uint32_t a2, uint32_t a3, int32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)) {
    if (a4 >= 0xff) {
        return CALL_THIS(((uint32_t *)*self)[0x4c / 4], self, a1, a2, a3, a5, a6, a7);
    }
    uint32_t r = CALL_THIS(((uint32_t *)*a1)[0x40 / 4], a1);
    if ((r & 0xff) == 0) {
        return CALL_THIS(((uint32_t *)*self)[0x10 / 4], self, a1, a2, a3, a4, a5, a6, a7);
    }
    return CALL_THIS(((uint32_t *)*self)[0x20 / 4], self, a1, a2, a3, a4, a5, a6, a7);
}
