#include "../decomp.h"

/* vector destructor iterator: calls dtor(thiscall) on each element from last to first */
GAME_FN(0x5c3c2d, STDCALL, void, VectorDtorIterator_5c3c2d, (uint32_t ptr, uint32_t size, uint32_t count, uint32_t dtor)) {
    ptr += size * count;
    for (;;) {
        count--;
        if ((int32_t)count < 0) break;
        ptr -= size;
        CALL_THIS(dtor, ptr);
    }
}
