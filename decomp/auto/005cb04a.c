#include "../types/crt_file.h"

/* flushes a stream, then commits it to disk if the stream was opened with the commit flag */
GAME_FN(0x5cb04a, CDECLCALL, int32_t, Crt_FlushCommit, (CrtFile *file)) {
    if (CALL(Crt_Flush, file) != 0) return -1;
    if (file->flags & 0x4000) return CALL(CRT_Commit, file->fd) != 0 ? -1 : 0;
    return 0;
}
