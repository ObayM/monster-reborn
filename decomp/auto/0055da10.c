#include "../decomp.h"

/* calls GameFile_LoadIntoVector on a temp object with (&arg1, this+4), destroys the temp, then releases the refcounted string arg2 */
GAME_FN(0x55da10, THISCALL, uint32_t, ByteBuffer_LoadFile, (uint32_t self, uint32_t arg1, uint8_t *arg2, uint32_t arg3, uint32_t arg4)) {
    uint32_t tmp[12];
    uint32_t r;
    uint8_t c;
    CALL(GameFile_Construct, (uint32_t)tmp);
    r = CALL(GameFile_LoadIntoVector, (uint32_t)tmp, (uint32_t)STACK_ARGS(uint32_t, 0), self + 4);
    CALL(GameFile_Destruct, (uint32_t)tmp);
    if (arg2 != 0) {
        c = arg2[-1];
        if (c != 0 && c != 0xff) {
            arg2[-1] = (uint8_t)(c - 1);
            return r;
        }
        CALL(Mem_Free, (uint32_t)(arg2 - 1));
    }
    return r;
}
