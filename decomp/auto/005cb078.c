#include "../types/crt_file.h"

/* CRT _flush: writes out what a stream has buffered and resets the buffer */
GAME_FN(0x5cb078, CDECLCALL, int32_t, Crt_Flush, (CrtFile *file)) {
    int32_t result = 0;
    if ((file->flags & 3) == 2 && (file->flags & 0x108)) {
        int32_t pending = (int32_t)(file->next - file->base);
        if (pending > 0) {
            int32_t written = (int32_t)CALL(Crt_WriteFile, file->fd, file->base, pending);
            if (written == pending) {
                if (file->flags & 0x80) file->flags &= 0xfffffffd;
            } else {
                file->flags |= 0x20;
                result = -1;
            }
        }
    }
    file->count = 0;
    file->next = file->base;
    return result;
}
