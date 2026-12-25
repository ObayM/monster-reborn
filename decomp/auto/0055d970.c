#include "../decomp.h"

/* enters a transaction guard, assigns through self+4, leaves the guard, then releases an old refcounted buffer */
GAME_FN(0x55d970, THISCALL, uint32_t, ByteBuffer_SaveFile,
        (uint32_t self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4))
{
    uint32_t guard[12];
    uint32_t result;
    uint32_t release_ptr;

    CALL(GameFile_Construct, (uint32_t)guard);

    result = CALL(GameFile_SaveVector, (uint32_t)guard,
                       (uint32_t)STACK_ARGS(uint32_t, 0),
                       self + 4);

    CALL(GameFile_Destruct, (uint32_t)guard);

    release_ptr = ((volatile uint32_t *)STACK_ARGS(uint32_t, 0))[1];
    if (release_ptr != 0) {
        uint8_t refcount = *(volatile uint8_t *)(release_ptr - 1);

        if (refcount != 0 && refcount != 0xff) {
            *(volatile uint8_t *)(release_ptr - 1) = (uint8_t)(refcount - 1);
            return result;
        }
        CALL(Mem_Free, release_ptr - 1);
    }

    return result;
}
