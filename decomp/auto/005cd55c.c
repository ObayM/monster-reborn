#include "../decomp.h"

/* what the CRT keeps about an open file, in blocks of 32 */
typedef struct {
    uint32_t handle;
    uint8_t flags;              /* 0x20 append, 0x40 a device, 0x80 text mode */
    uint8_t unknown5[0x1f];
} LowioFile;
_Static_assert(sizeof(LowioFile) == 0x24, "LowioFile");

/* CRT _write: writes to an fd table entry, with text-mode LF->CRLF translation,
    append seek and Ctrl-Z EOF handling */
GAME_FN(0x5cd55c, CDECLCALL, int32_t, Crt_WriteFileUnlocked, (uint32_t fd, char *buf, uint32_t count))
{
    uint32_t total = 0;
    uint32_t added = 0;
    uint32_t written;
    uint32_t error;
    char translated[0x401];
    LowioFile **block;
    uint32_t index;

    if (count == 0)
        return 0;

    block = &((LowioFile **)ADDR(Lowio_Blocks))[(int32_t)fd >> 5];
    index = fd & 0x1f;

    if ((*block)[index].flags & 0x20)
        CALL(Crt_SeekFileUnlocked, fd, 0, 2);

    {
        LowioFile *entry = *block + index;
        if (!(entry->flags & 0x80)) {
            if (!WIN32(WriteFile, entry->handle, buf, count, &written, 0)) {
                error = WIN32(GetLastError);
            } else {
                error = 0;
                total = written;
            }
        } else {
            char *cursor = buf;
            error = 0;
            for (;;) {
                char *out = translated;
                uint32_t len;
                uint32_t handle;
                while (count > (uint32_t)(cursor - buf)) {
                    char c = *cursor++;
                    if (c == '\n') {
                        added++;
                        *out++ = '\r';
                    }
                    *out++ = c;
                    if ((int32_t)(out - translated) >= 0x400)
                        break;
                }
                len = (uint32_t)(out - translated);
                handle = (*block)[index].handle;
                if (!WIN32(WriteFile, handle, translated, len, &written, 0)) {
                    error = WIN32(GetLastError);
                    break;
                }
                total += written;
                if ((int32_t)written < (int32_t)len)
                    break;
                if (count <= (uint32_t)(cursor - buf))
                    break;
            }
        }
    }

    /* the added carriage returns do not count */
    if (total != 0)
        return (int32_t)(total - added);
    if (error != 0) {
        if (error == 5) {
            *(uint32_t *)CALL(Crt_GetErrnoPtr) = 9;
            *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 5;
        } else {
            CALL(Errno_MapOsError, error);
        }
        return -1;
    }
    /* a Ctrl-Z to a device is not an error */
    if (((*block)[index].flags & 0x40) && (*(uint8_t *)buf == 0x1a))
        return 0;
    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 0x1c;
    *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
    return -1;
}
