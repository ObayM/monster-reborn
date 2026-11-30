#include "../decomp.h"

/* calls the deleting-destructor-style virtual (vtable[0], arg 0) on each 16-byte element in [first, last) */
GAME_FN(0x478450, STDCALL, void, Array_DestroyRange_478450, (uint8_t *first, uint8_t *last)) {
    for (; first != last; first += 0x10) {
        CALL_THIS(((uint32_t *)*(uint32_t *)first)[0], first, 0);
    }
}
