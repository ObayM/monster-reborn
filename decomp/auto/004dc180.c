#include "../decomp.h"

/* blends src through two 256-entry lookup tables selected by shiftSrc/shiftDst, storing RGB+0 into self */
GAME_FN(0x4dc180, THISCALL, void, Pixel32_MixScaled, (uint8_t *self, uint8_t *src, int32_t shiftSrc, int32_t shiftDst)) {
    const uint8_t *tbl = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t offSrc = (uint32_t)shiftSrc << 8;
    uint32_t offDst = (uint32_t)shiftDst << 8;
    self[2] = (uint8_t)(tbl[offSrc + src[2]] + tbl[offDst + self[2]]);
    self[1] = (uint8_t)(tbl[offSrc + src[1]] + tbl[offDst + self[1]]);
    self[0] = (uint8_t)(tbl[offSrc + src[0]] + tbl[offDst + self[0]]);
    self[3] = 0;
}
