#include "../decomp.h"

/* CRT _lock_file: lazily initialise and enter the critical section for a stream or lock index */
GAME_FN(0x5ce04f, CDECLCALL, uint32_t, CRT_LockIndexed, (int32_t idx)) {
    uint32_t table = GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + (idx >> 5) * 4);
    uint8_t *entry = (uint8_t *)table + (idx & 0x1f) * 0x24;
    if (FIELD(int32_t, entry, 8) == 0) {
        CALL(Crt_Lock, 0x11);
        if (FIELD(int32_t, entry, 8) == 0) {
            WIN32(InitializeCriticalSection, entry + 0xc);
            FIELD(int32_t, entry, 8) += 1;
        }
        CALL(Crt_Unlock, 0x11);
    }
    return WIN32(EnterCriticalSection, GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + (idx >> 5) * 4) + (idx & 0x1f) * 0x24 + 0xc);
}
