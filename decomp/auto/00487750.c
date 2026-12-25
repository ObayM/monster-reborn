#include "../decomp.h"

/* returns pointer to the object's 16-bit field at +0x1c, refreshing it from a source when a flag byte is set */
GAME_FN(0x487750, THISCALL, uint32_t, FusionMark_GetSpot, (uint32_t self)) {
    uint32_t src = *(uint32_t *)(self + 0x20);
    if (*(uint8_t *)(src + 4) != 0) {
        uint32_t out = (uint32_t)((uint8_t *)guest_frame() + 2);
        uint32_t r = CALL(CardView_GetSpot, src, out);
        uint16_t v = *(uint16_t *)r;
        *(uint16_t *)(self + 0x1c) = v;
    }
    return self + 0x1c;
}
