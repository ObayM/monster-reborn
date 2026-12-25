#include "../decomp.h"

/* CRT _lock_file-style: lazily init and enter the critical section for stream/lock index */
GAME_FN(0x5ce04f, CDECLCALL, uint32_t, CRT_LockIndexed, (int32_t idx)) {
    int32_t slot = idx >> 5;
    uint32_t off = (uint32_t)(idx & 0x1f) * 0x24;
    uint8_t *ent = (uint8_t *)GAME_VAR(uint32_t, 0xa585c0 + slot * 4) + off;
    if (FIELD(int32_t, ent, 8) == 0) {
        CALL(CrtLock_5c646e, 0x11);
        if (FIELD(int32_t, ent, 8) == 0) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da1b8), (uint32_t)(ent + 0xc));
            FIELD(int32_t, ent, 8) = FIELD(int32_t, ent, 8) + 1;
        }
        CALL(LeaveCriticalSectionByIndex_5c64cf, 0x11);
    }
    return CALL_STD(GAME_VAR(uint32_t, 0x5da1fc), GAME_VAR(uint32_t, 0xa585c0 + slot * 4) + off + 0xc);
}
