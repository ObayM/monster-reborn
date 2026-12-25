#include "../decomp.h"

/* find a free FILE stream slot (_getstream), allocating a new one if needed; returns locked stream or NULL */
GAME_FN(0x5cba9f, CDECLCALL, uint32_t, GetStream_5cba9f, (void)) {
    uint32_t edi = 0;
    int32_t i;
    uint32_t p;

    CALL(CrtLock_5c646e, 2);
    i = 0;
    if (GAME_VAR(int32_t, 0xa596e0) > 0) {
        do {
            p = ((uint32_t *)GAME_VAR(uint32_t, 0xa586c4))[i];
            if (p == 0) {
                uint32_t off = (uint32_t)i << 2;
                uint32_t m = CALL(malloc_5c5b32, 0x38);
                GAME_VAR(uint32_t, 0xa586c4);
                FIELD(uint32_t, GAME_VAR(uint32_t, 0xa586c4), off) = m;
                p = FIELD(uint32_t, GAME_VAR(uint32_t, 0xa586c4), off);
                if (p == 0)
                    break;
                CALL_STD(GAME_VAR(uint32_t, 0x5da1b8), p + 0x20);
                p = FIELD(uint32_t, GAME_VAR(uint32_t, 0xa586c4), off);
                CALL_STD(GAME_VAR(uint32_t, 0x5da1fc), p + 0x20);
                edi = FIELD(uint32_t, GAME_VAR(uint32_t, 0xa586c4), off);
                goto init;
            }
            if ((FIELD(uint8_t, p, 0xc) & 0x83) == 0) {
                CALL(Crt_LockEntry, i, p);
                p = ((uint32_t *)GAME_VAR(uint32_t, 0xa586c4))[i];
                if ((FIELD(uint8_t, p, 0xc) & 0x83) == 0) {
                    edi = ((uint32_t *)GAME_VAR(uint32_t, 0xa586c4))[i];
                    goto init;
                }
                CALL(CrtUnlock_5caf1c, i, p);
            }
            i++;
        } while (i < GAME_VAR(int32_t, 0xa596e0));
    }
    goto done;
init:
    if (edi != 0) {
        FIELD(uint32_t, edi, 0x10) |= 0xffffffffu;
        FIELD(uint32_t, edi, 0x4) = 0;
        FIELD(uint32_t, edi, 0xc) = 0;
        FIELD(uint32_t, edi, 0x8) = 0;
        FIELD(uint32_t, edi, 0x0) = 0;
        FIELD(uint32_t, edi, 0x1c) = 0;
    }
done:
    CALL(LeaveCriticalSectionByIndex_5c64cf, 2);
    return edi;
}
