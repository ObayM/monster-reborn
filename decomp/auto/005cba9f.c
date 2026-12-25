#include "../decomp.h"

/* find a free FILE stream slot (_getstream), allocating a new one if needed; returns locked stream or NULL */
GAME_FN(0x5cba9f, CDECLCALL, uint32_t, Crt_GetStream, (void)) {
    uint32_t stream = 0;

    CALL(Crt_Lock, 2);
    for (int32_t i = 0; i < Stdio_StreamCount; i++) {
        uint32_t entry = ((uint32_t *)Stdio_Streams)[i];
        if (entry == 0) {
            FIELD(uint32_t, Stdio_Streams, 4 * i) = CALL(Crt_Malloc, 0x38);
            entry = ((uint32_t *)Stdio_Streams)[i];
            if (entry == 0)
                break;
            WIN32(InitializeCriticalSection, entry + 0x20);
            entry = ((uint32_t *)Stdio_Streams)[i];
            WIN32(EnterCriticalSection, entry + 0x20);
            stream = ((uint32_t *)Stdio_Streams)[i];
            break;
        }
        if ((FIELD(uint8_t, entry, 0xc) & 0x83) == 0) {
            CALL(Crt_LockEntry, i, entry);
            entry = ((uint32_t *)Stdio_Streams)[i];
            if ((FIELD(uint8_t, entry, 0xc) & 0x83) == 0) {
                stream = ((uint32_t *)Stdio_Streams)[i];
                break;
            }
            CALL(Crt_UnlockEntry, i, entry);
        }
    }
    if (stream != 0) {
        FIELD(uint32_t, stream, 0x10) |= 0xffffffff;
        FIELD(uint32_t, stream, 0x4) = 0;
        FIELD(uint32_t, stream, 0xc) = 0;
        FIELD(uint32_t, stream, 0x8) = 0;
        FIELD(uint32_t, stream, 0x0) = 0;
        FIELD(uint32_t, stream, 0x1c) = 0;
    }
    CALL(Crt_Unlock, 2);
    return stream;
}
