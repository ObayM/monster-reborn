#include "../decomp.h"

/* flush and clear a CRT file's buffer state when it is marked active */
GAME_FN(0x5cb357, CDECLCALL, void, CrtFile_Reset_5cb357, (uint32_t in_use, uint8_t *file)) {
    if ((in_use != 0) && ((file[0x0d] & 0x10) != 0)) {
        CALL_CDECL(0x5cb078, file);
        file[0x0d] &= 0xee;
        FIELD(uint32_t, file, 0x18) = 0;
        FIELD(uint32_t, file, 0x00) = 0;
        FIELD(uint32_t, file, 0x08) = 0;
    }
}
