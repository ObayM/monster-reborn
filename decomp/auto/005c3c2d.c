#include "../decomp.h"

/* Calls the destructor on each element of an array, last one first. */
GAME_FN(0x5c3c2d, STDCALL, void, Array_DestructEach, (uint32_t element, uint32_t size, uint32_t count, uint32_t dtor)) {
    element += size * count;
    while ((int32_t)--count >= 0) {
        element -= size;
        CALL_THIS(dtor, element);
    }
}
