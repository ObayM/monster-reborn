#include "../decomp.h"

/* returns whether entry param_1 in the table at Chat_Instance+0x1b8 is greater than zero, if initialized */
GAME_FN(0x48dd20, CDECLCALL, uint32_t, Chat_IsLineShown, (int32_t index)) {
    if (CALL(Duel_IsNetGame) == 0) {
        return 0;
    }
    {
        int32_t v = (int32_t)FIELD(uint32_t, (void *)Chat_Instance, 0x1b8 + index * 4);
        return (v > 0) ? 1u : 0u;
    }
}
