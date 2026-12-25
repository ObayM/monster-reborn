#include "../types/crt_file.h"

/* The C library's fread without the stream lock. */
GAME_FN(0x5c59d2, CDECLCALL, uint32_t, Crt_FReadLocked,
        (uint8_t *dest, uint32_t size, uint32_t count, CrtFile *file)) {
    uint32_t total = size * count;
    if (total == 0) {
        return 0;
    }
    uint32_t remaining = total;
    uint32_t buffer_size = (*(uint16_t *)&file->flags & 0x10c) ? file->buffer_size : 0x1000;
    do {
        uint32_t left;
        if ((*(uint16_t *)&file->flags & 0x10c) && (left = file->count) != 0) {
            uint32_t n = remaining < left ? remaining : left;
            CALL(Memory_MoveBlock, dest, file->next, n);
            remaining -= n;
            file->count -= n;
            file->next += n;
            dest += n;
        } else if (remaining < buffer_size) {
            int32_t c = (int32_t)CALL(Crt_Filbuf, file);
            if (c == -1) {
                return (total - remaining) / size;
            }
            *dest = (uint8_t)c;
            buffer_size = file->buffer_size;
            dest++;
            remaining--;
        } else {
            uint32_t n = remaining;
            if (buffer_size != 0) {
                n = remaining - (remaining % buffer_size);
            }
            int32_t got = (int32_t)CALL(Crt_ReadLocked, file->fd, dest, n);
            if (got == 0) {
                file->flags |= 0x10;
                return (total - remaining) / size;
            }
            if (got == -1) {
                file->flags |= 0x20;
                return (total - remaining) / size;
            }
            remaining -= (uint32_t)got;
            dest += got;
        }
    } while (remaining != 0);
    return count;
}
