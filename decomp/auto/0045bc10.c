#include "../decomp.h"

/* forwards the first argument to 0x54a2d0 (cdecl) and returns its result; second stack arg unused */
GAME_FN(0x45bc10, STDCALL, uint32_t, sub_45bc10, (uint32_t arg1, uint32_t arg2)) {
    (void)arg2;
    return CALL_CDECL(0x54a2d0, arg1);
}
