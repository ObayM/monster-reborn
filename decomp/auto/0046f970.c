#include "../decomp.h"

/* fills a 4-dword rect/range struct from two fields at this+0x90/+0x94, with -1 meaning 10 */
GAME_FN(0x46f970, THISCALL, void, Rect_FromIndex_46f970, (uint32_t *self, int32_t index, uint32_t *out)) {
    if (index == -1) {
        index = 10;
    }
    out[0] = FIELD(uint32_t, self, 0x90) * (uint32_t)index;
    out[2] = (uint32_t)(index + 1) * FIELD(uint32_t, self, 0x90);
    out[1] = 0;
    out[3] = FIELD(uint32_t, self, 0x94);
}
