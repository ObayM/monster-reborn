#include "../decomp.h"

/* draws the object's three-part model into a target unless state == 1 */
GAME_FN(0x472fe0, THISCALL, void, ThreePart_MaybeDraw_472fe0, (uint32_t *self, uint32_t *target)) {
    if (FIELD(int32_t, self, 0xbc) != 1) {
        CALL_THIS(0x461e40, self, target, (uint32_t *)((uint8_t *)self + 0x1e0));
    }
}
