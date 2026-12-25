#include "../decomp.h"

/* CRT wrapper for fread: lock the stream, do the read, unlock it again */
GAME_FN(0x5c59a3, CDECLCALL, uint32_t, Crt_FRead, (uint8_t *buf, uint32_t size, uint32_t count, uint32_t *stream)) {
    CALL(CRT_LockFile, stream);
    uint32_t read = CALL(Crt_FReadLocked, buf, size, count, stream);
    CALL(CRT_UnlockFile, stream);
    return read;
}
