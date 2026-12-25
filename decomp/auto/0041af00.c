#include "../decomp.h"

/* calls vtable[0] of the global object at TextLayout_Factory with param, returns param */
GAME_FN(0x41af00, CDECLCALL, uint32_t, TextLayout_CreateStyle, (uint32_t param)) {
    void **obj = GAME_VAR(void **, ADDR(TextLayout_Factory));
    CALL_THIS(((uint32_t *)*obj)[0], obj, param);
    return param;
}
