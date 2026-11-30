#include "../decomp.h"

/* C runtime fseek(FILE *stream, long offset, int whence) */
GAME_FN(0x5c5793, CDECLCALL, int32_t, fseek_5c5793, (uint8_t *stream, int32_t offset, int32_t whence)) {
    uint32_t flags = FIELD(uint32_t, stream, 0xc);
    if ((flags & 0x83) == 0 || (whence != 0 && whence != 1 && whence != 2)) {
        uint32_t *perr = (uint32_t *)CALL_CDECL(0x5c8513);
        *perr = 0x16;
        return -1;
    }
    flags = (flags & ~0xffu) | ((flags & 0xff) & 0xef);
    FIELD(uint32_t, stream, 0xc) = flags;
    if (whence == 1) {
        uint32_t pos = CALL_CDECL(0x5c5842, stream);
        offset = (int32_t)((uint32_t)offset + pos);
        whence = 0;
    }
    CALL_CDECL(0x5cb078, stream);
    flags = FIELD(uint32_t, stream, 0xc);
    if (flags & 0x80) {
        flags = (flags & ~0xffu) | ((flags & 0xff) & 0xfc);
        FIELD(uint32_t, stream, 0xc) = flags;
    } else if ((flags & 1) && (flags & 8) && !(flags & 0x400)) {
        FIELD(uint32_t, stream, 0x18) = 0x200;
    }
    uint32_t r = CALL_CDECL(0x5cb381, FIELD(uint32_t, stream, 0x10), offset, whence);
    return (int32_t)((r != 0xffffffffu) ? 0 : -1);
}
