#include "../decomp.h"

/* checks p1/p2 via Codec_VerifyChecksum; on failure records an error with Codec_Unpack9Bit and returns 0 */
GAME_FN(0x439ff0, THISCALL, uint32_t, Codec_VerifyAndUnpack, (uint32_t self, uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t ok = CALL_THIS(AT_Codec_VerifyChecksum, self, p1, p2);
    if (ok == 0) {
        CALL(Codec_Unpack9Bit, self, p1 + 4, p2, p3, 0x35, 0x12b);
        ok = 0;
    }
    return ok;
}
