#include "../decomp.h"

/* adjusts the this pointer by the vtordisp offset stored just before it, then tail-calls ScaleValue_492350 */
GAME_FN(0x492340, THISCALL, uint32_t, sub_492340, (void *self)) {
    uint32_t offset = *(uint32_t *)((uint8_t *)self - 4);
    return CALL(ScaleValue_492350, (uint8_t *)self - offset);
}
