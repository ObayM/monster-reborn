#include "../decomp.h"

/* draws the object's three-part model into a target unless state == 1 */
GAME_FN(0x472fe0, THISCALL, void, ThreePart_MaybeDraw, (uint32_t *self, uint32_t *target)) {
    if (FIELD(int32_t, self, 0xbc) != 1) {
        CALL(UI_DrawElement, self, target, (uint32_t *)((uint8_t *)self + 0x1e0));
    }
}
