#include "../decomp.h"

/* checks that the object is set up, then runs two validation/step calls on it */
GAME_FN(0x5c08d0, CDECLCALL, uint32_t, sub_5c08d0, (uint32_t *param_1, uint32_t param_2)) {
    if (*param_1 == 0) {
        return 0;
    }
    if ((CALL_CDECL(0x5c0a20, param_1) & 0xff) == 0) {
        return 0;
    }
    return (CALL_CDECL(0x5c0a90, param_1, param_2) & 0xff) != 0;
}
