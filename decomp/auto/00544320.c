#include "../decomp.h"

/* returns the count of 16-byte elements between the end and begin pointers kept at +8/+4, or 0 if empty */
GAME_FN(0x544320, THISCALL, int32_t, Vector_CountRefs, (uint8_t *self))
{
    uint32_t begin = *(uint32_t *)(self + 4);
    if (begin == 0) {
        return 0;
    }
    return (int32_t)(*(uint32_t *)(self + 8) - begin) >> 4;
}
