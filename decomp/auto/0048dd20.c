#include "../decomp.h"

/* returns whether entry param_1 in the table at 0x5f340c+0x1b8 is greater than zero, if initialized */
GAME_FN(0x48dd20, CDECLCALL, uint32_t, sub_48dd20, (int32_t index)) {
    if (CALL_CDECL(0x44b980) == 0) {
        return 0;
    }
    {
        int32_t v = (int32_t)FIELD(uint32_t, (void *)GAME_VAR(uint32_t, 0x5f340c), 0x1b8 + index * 4);
        return (v > 0) ? 1u : 0u;
    }
}
