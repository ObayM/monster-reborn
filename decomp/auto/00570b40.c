#include "../decomp.h"

/* returns 0 if sub_5699a0(a, 0x592) is nonzero, else the result of sub_570af0(a) */
GAME_FN(0x570b40, CDECLCALL, uint32_t, sub_570b40, (uint32_t a)) {
    if (CALL_CDECL(0x5699a0, a, 0x592) != 0) {
        return 0;
    }
    return CALL_CDECL(0x570af0, a);
}
