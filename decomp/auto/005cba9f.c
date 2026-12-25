#include "../decomp.h"

/* find a free FILE stream slot (_getstream), allocating a new one if needed; returns locked stream or NULL */
GAME_FN(0x5cba9f, CDECLCALL, uint32_t, Crt_GetStream, (void)) {
    uint32_t edi = 0;
    int32_t i;
    uint32_t p;

    CALL(Crt_Lock, 2);
    i = 0;
    if (Stdio_StreamCount > 0) {
        do {
            p = ((uint32_t *)Stdio_Streams)[i];
            if (p == 0) {
                uint32_t off = (uint32_t)i << 2;
                uint32_t m = CALL(Crt_Malloc, 0x38);
                Stdio_Streams;
                FIELD(uint32_t, Stdio_Streams, off) = m;
                p = FIELD(uint32_t, Stdio_Streams, off);
                if (p == 0)
                    break;
                WIN32(InitializeCriticalSection, p + 0x20);
                p = FIELD(uint32_t, Stdio_Streams, off);
                WIN32(EnterCriticalSection, p + 0x20);
                edi = FIELD(uint32_t, Stdio_Streams, off);
                goto init;
            }
            if ((FIELD(uint8_t, p, 0xc) & 0x83) == 0) {
                CALL(Crt_LockEntry, i, p);
                p = ((uint32_t *)Stdio_Streams)[i];
                if ((FIELD(uint8_t, p, 0xc) & 0x83) == 0) {
                    edi = ((uint32_t *)Stdio_Streams)[i];
                    goto init;
                }
                CALL(Crt_UnlockEntry, i, p);
            }
            i++;
        } while (i < Stdio_StreamCount);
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
    CALL(Crt_Unlock, 2);
    return edi;
}
