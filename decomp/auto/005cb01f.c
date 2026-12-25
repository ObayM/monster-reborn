#include "../decomp.h"

/* the C library: frees a file's buffer */
GAME_FN(0x5cb01f, CDECLCALL, void, Crt_FreeBuffer, (uint32_t file)) {
    if (!(FIELD(uint32_t, file, 0xc) & 0x83) || !(FIELD(uint32_t, file, 0xc) & 8)) return;
    CALL(Crt_Free, FIELD(uint32_t, file, 8));
    FIELD(uint16_t, file, 0xc) &= 0xfbf7;
    FIELD(uint32_t, file, 0) = 0;
    FIELD(uint32_t, file, 8) = 0;
    FIELD(uint32_t, file, 4) = 0;
}
