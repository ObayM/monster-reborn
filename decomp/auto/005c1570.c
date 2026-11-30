#include "../decomp.h"

/* returns 0 only when the global object is active, mode is 2, and the check at 0x5c1960 fails */
GAME_FN(0x5c1570, CDECLCALL, uint32_t, sub_5c1570, (uint32_t param_1)) {
    uint32_t obj = GAME_VAR(uint32_t, 0xa538ac);
    if (obj != 0) {
        uint32_t *vtbl = *(uint32_t **)obj;
        uint32_t r = CALL_THIS(vtbl[7], obj);
        if ((r & 0xff) != 0 && GAME_VAR(int32_t, 0xa538b0) == 2) {
            r = CALL_CDECL(0x5c1960, param_1);
            if ((r & 0xff) == 0) {
                return r;
            }
        }
    }
    return 1;
}
