#include "../decomp.h"

/* calls a constructor once for each of count elements */
GAME_FN(0x5c3e67, STDCALL, void, Array_ConstructEach, (uint8_t *ptr, int32_t stride, int32_t count, uint32_t fn, uint32_t unused)) {
    for (int32_t i = 0; i < count; i++) {
        CALL_THIS(fn, ptr);
        ptr += stride;
    }
}
