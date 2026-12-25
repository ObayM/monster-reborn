#include "../decomp.h"

/* returns the format pointer of the complete reader, read through an adjusted this */
GAME_FN(0x4923c0, THISCALL, uint32_t, PcmReader_GetWaveFormat, (void *self)) {
    uint32_t vtordisp = *(uint32_t *)((uint8_t *)self - 4);
    uint8_t *reader = (uint8_t *)self - vtordisp;
    return FIELD(uint32_t, reader, -0x10);
}
