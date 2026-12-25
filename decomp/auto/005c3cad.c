#include "../decomp.h"

/* Calls the function once per element, stepping back from the given one. */
GAME_FN(0x5c3cad, STDCALL, void, Array_UnwindDestruct, (uint32_t element, uint32_t size, uint32_t count, uint32_t dtor)) {
    while ((int32_t)--count >= 0) {
        element -= size;
        CALL_THIS(dtor, element);
    }
}
