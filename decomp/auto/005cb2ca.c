#include "../types/crt_file.h"

/* initializes one of two 4KB buffered streams backed by shared global buffers */
GAME_FN(0x5cb2ca, CDECLCALL, uint32_t, Stream_Init, (CrtFile *file)) {
    if (CALL(CRT_FdIsDevice, file->fd) == 0)
        return 0;
    if (file != (CrtFile *)0x5f1c38 && file != (CrtFile *)0x5f1c58)
        return 0;
    uint32_t idx = (file == (CrtFile *)0x5f1c38) ? 0 : 1;
    GAME_VAR(uint32_t, 0x0a53b50)++;
    if ((FIELD(uint16_t, file, 0x0c) & 0x10c) != 0)
        return 0;
    uint32_t *slot = &GAME_VAR(uint32_t, 0x0a53b58) + idx;
    uint32_t buffer = *slot;
    if (buffer == 0) {
        buffer = CALL(Crt_Malloc, 0x1000);
        *slot = buffer;
        if (buffer == 0) {
            /* no memory: fall back to the one-character buffer inside the FILE itself */
            uint32_t inline_buffer = (uint32_t)(uintptr_t)&file->char_buffer;
            file->base = (uint8_t *)inline_buffer;
            file->next = (uint8_t *)inline_buffer;
            file->buffer_size = 2;
            file->count = 2;
            FIELD(uint16_t, file, 0x0c) |= 0x1102;
            return 1;
        }
    }
    file->buffer_size = 0x1000;
    file->base = (uint8_t *)buffer;
    file->next = (uint8_t *)buffer;
    file->count = 0x1000;
    FIELD(uint16_t, file, 0x0c) |= 0x1102;
    return 1;
}
