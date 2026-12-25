#include "../decomp.h"

/* forwards (obj, arg) to the handler at [obj->field0 + 0x1c] with that pointer in ECX, records arg at +0x190 on success */
GAME_FN(0x54c830, THISCALL, int32_t, Movie_SetVolume, (void *self, uint32_t arg)) {
    uint32_t obj = FIELD(uint32_t, self, 0x1bc);
    if (obj == 0) {
        return -1;
    }
    uint32_t vtbl = FIELD(uint32_t, (void *)(uintptr_t)obj, 0);
    uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x1c);
    int32_t r = (int32_t)CALL_THIS(fn, (void *)(uintptr_t)vtbl, (void *)(uintptr_t)obj, arg);
    if (r == 0) {
        FIELD(uint32_t, self, 0x190) = arg;
    }
    return r;
}
