#include "../decomp.h"

/* calls a thiscall callback once per element: this = start, start+stride, ... for count elements */
GAME_FN(0x477e40, STDCALL, uint32_t, ArrayForEach_477e40, (uint32_t start, uint32_t stride, int32_t count, uint32_t fn)) {
    uint32_t eax = (uint32_t)count - 1;
    uint32_t n;
    if ((int32_t)eax < 0) {
        return eax;
    }
    n = eax + 1;
    do {
        eax = CALL_THIS(fn, start, 0);
        start += stride;
        n--;
    } while (n != 0);
    return eax;
}
