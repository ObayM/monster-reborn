#include "../types/crt_file.h"

/* flush and clear a CRT file's buffer state when it is marked active */
GAME_FN(0x5cb357, CDECLCALL, void, CrtFile_Reset, (uint32_t in_use, CrtFile *file)) {
    if (in_use != 0 && (FIELD(uint8_t, file, 0x0d) & 0x10) != 0) {
        CALL(Crt_Flush, file);
        FIELD(uint8_t, file, 0x0d) &= 0xee;
        file->buffer_size = 0;
        file->next = NULL;
        file->base = NULL;
    }
}
