#include "../decomp.h"

/* returns the address of the format header of the real object */
GAME_FN(0x493650, THISCALL, int32_t, Mp3File_GetFormat, (uint8_t *self)) {
    uint32_t base = (uint32_t)self - *(uint32_t *)(self - 4);
    return (int32_t)(base - 0x30);
}
