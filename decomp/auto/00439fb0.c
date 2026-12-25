#include "../decomp.h"

/* prepares data via Codec_Pack9Bit, then runs Checksum4 on the result and returns its value */
GAME_FN(0x439fb0, THISCALL, uint32_t, Codec_PackWithChecksum, (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3)) {
    CALL(Codec_Pack9Bit, self, a1, a2, a3 + 4, 5, 0x12b);
    return CALL(Codec_WriteChecksum, a3, a2);
}
