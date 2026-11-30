#include "../decomp.h"

/* CRT lock helper: locks entry by index; low indices use the static lock table, others enter the critical section in the given block */
GAME_FN(0x5caeca, CDECLCALL, uint32_t, Crt_LockEntry_5caeca, (int32_t index, uint32_t block)) {
    if (index < 0x14) {
        CALL_CDECL(0x5c646e, index + 0x1c);
        return 0;
    }
    return CALL_STD(GAME_VAR(uint32_t, 0x5da1fc), block + 0x20);
}
