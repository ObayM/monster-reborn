#include "../decomp.h"

/* number of elements in a pointer array: (end - begin) / 4, or 0 when empty */
GAME_FN(0x45bb00, THISCALL, int32_t, PtrArray_GetCount_45bb00, (uint32_t *self)) {
    uint32_t begin = FIELD(uint32_t, self, 0x04);
    uint32_t end;
    if (begin == 0) {
        return 0;
    }
    end = FIELD(uint32_t, self, 0x0c);
    return (int32_t)(end - begin) >> 2;
}
