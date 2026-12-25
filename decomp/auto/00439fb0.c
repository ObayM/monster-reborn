#include "../decomp.h"

/* packs data via Codec_Pack9Bit, then writes the checksum in front of it */
GAME_FN(0x439fb0, THISCALL, uint32_t, Codec_PackWithChecksum, (uint32_t self, uint32_t src, uint32_t count, uint32_t dst)) {
    CALL(Codec_Pack9Bit, self, src, count, dst + 4, 5, 0x12b);
    return CALL(Codec_WriteChecksum, dst, count);
}
