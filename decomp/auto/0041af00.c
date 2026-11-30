#include "../decomp.h"

/* calls vtable[0] of the global object at 0x5f33d4 with param, returns param */
GAME_FN(0x41af00, CDECLCALL, uint32_t, sub_41af00, (uint32_t param)) {
    void **obj = GAME_VAR(void **, 0x5f33d4);
    CALL_THIS(((uint32_t *)*obj)[0], obj, param);
    return param;
}
