#include "../types/crt_file.h"

/* the two FILE objects this serves, and their shared 4KB buffers next to Crt_OpenStreamCount */
#define STREAM_FILE0 ((CrtFile *)0x5f1c38)
#define STREAM_FILE1 ((CrtFile *)0x5f1c58)
#define STREAM_BUFFERS GAME_VAR(uint32_t, 0x0a53b58)
/* the CRT reads and sets the low half of CrtFile.flags as one 16-bit word */
#define STREAM_FLAGS(file) (*(uint16_t *)&(file)->flags)

/* initializes one of two 4KB buffered streams backed by shared global buffers */
GAME_FN(0x5cb2ca, CDECLCALL, uint32_t, Stream_Init, (CrtFile *file)) {
    if (CALL(CRT_FdIsDevice, file->fd) == 0)
        return 0;
    if (file != STREAM_FILE0 && file != STREAM_FILE1)
        return 0;
    uint32_t which = (file == STREAM_FILE0) ? 0 : 1;

    Crt_OpenStreamCount++;
    if ((STREAM_FLAGS(file) & 0x10c) != 0)
        return 0;

    uint32_t *slot = &STREAM_BUFFERS + which;
    uint32_t buffer = *slot;
    if (buffer == 0) {
        buffer = CALL(Crt_Malloc, 0x1000);
        *slot = buffer;
        if (buffer == 0) {
            /* no memory: fall back to the one-character buffer inside the FILE itself */
            uint8_t *inline_buffer = (uint8_t *)&file->char_buffer;
            file->base = inline_buffer;
            file->next = inline_buffer;
            file->buffer_size = 2;
            file->count = 2;
            STREAM_FLAGS(file) |= 0x1102;
            return 1;
        }
    }
    uint8_t *mem = (uint8_t *)buffer;
    file->buffer_size = 0x1000;
    file->base = mem;
    file->next = mem;
    file->count = 0x1000;
    STREAM_FLAGS(file) |= 0x1102;
    return 1;
}
