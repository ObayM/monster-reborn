#include "../decomp.h"

/* Locks the indexed table entry, invokes the handler, then releases the lock. */
GAME_FN(0x5cd4f7, CDECLCALL, uint32_t, IndexedTable_CallLocked_5cd4f7,
        (uint32_t index, uint32_t arg2, uint32_t arg3)) {
    if (index < GAME_VAR(uint32_t, 0xa586c0)) {
        uint32_t block = (&GAME_VAR(uint32_t, 0xa585c0))[(int32_t)index >> 5];
        uint8_t flags = *(uint8_t *)(block + (index & 0x1f) * 0x24 + 4);
        if ((flags & 1) != 0) {
            uint32_t result;
            CALL_CDECL(0x5ce04f, index);
            result = CALL_CDECL(0x5cd55c, index, arg2, arg3);
            CALL_CDECL(0x5ce0ae, index);
            return result;
        }
    }
    *(uint32_t *)CALL_CDECL(0x5c8513) = 9;
    *(uint32_t *)CALL_CDECL(0x5c851c) = 0;
    return 0xffffffffu;
}
