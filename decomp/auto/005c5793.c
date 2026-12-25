#include "../types/crt_file.h"

/* C runtime fseek(FILE *stream, long offset, int whence) */
GAME_FN(0x5c5793, CDECLCALL, int32_t, Crt_FSeekLocked, (CrtFile *stream, int32_t offset, int32_t whence)) {
    uint32_t flags = stream->flags;
    if ((flags & 0x83) == 0 || (whence != 0 && whence != 1 && whence != 2)) {
        *(uint32_t *)CALL(Crt_GetErrnoPtr) = 0x16;
        return -1;
    }
    stream->flags = flags & ~0x10;          /* forget end-of-file */
    if (whence == 1) {
        offset += (int32_t)CALL(Crt_FTellLocked, stream);
        whence = 0;
    }
    CALL(Crt_Flush, stream);
    flags = stream->flags;
    if (flags & 0x80) {
        stream->flags = flags & ~0x03;
    } else if ((flags & 0x01) && (flags & 0x08) && !(flags & 0x400)) {
        stream->buffer_size = 0x200;
    }
    uint32_t result = CALL(Crt_SeekFile, stream->fd, offset, whence);
    return result != 0xffffffff ? 0 : -1;
}
