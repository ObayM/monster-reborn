#include "../decomp.h"

/* forwards the first argument to Mem_Free (cdecl) and returns its result; second stack arg unused */
GAME_FN(0x45bc10, STDCALL, uint32_t, String_FreeBuffer, (uint32_t arg1, uint32_t arg2)) {
    (void)arg2;
    return CALL(Mem_Free, arg1);
}
