#include "../decomp.h"

/* iterates count elements at stride bytes apart, calling fn with each element pointer in ECX */
GAME_FN(0x5c3e67, STDCALL, void, Array_ForEachStride_5c3e67, (uint32_t ptr, int32_t stride, int32_t count, uint32_t fn, uint32_t unused)) {
    int32_t i;
    for (i = 0; i < count; i++) {
        uint32_t p = ptr;
        CALL_THIS(fn, p);
        ptr = p + (uint32_t)stride;
    }
}
