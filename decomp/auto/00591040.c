#include "../decomp.h"

typedef struct {
    uint16_t f0; /* 0x00 */
    uint16_t f1; /* 0x02 */
    uint16_t f2; /* 0x04 */
    uint16_t f3; /* 0x06 */
} Ctx_591040;
_Static_assert(offsetof(Ctx_591040, f0) == 0, "f0");
_Static_assert(offsetof(Ctx_591040, f1) == 2, "f1");
_Static_assert(offsetof(Ctx_591040, f2) == 4, "f2");
_Static_assert(offsetof(Ctx_591040, f3) == 6, "f3");

/* validates a descriptor against a lookup table and emits state events (returns 0, 0x7f or 0x80) */
GAME_FN(0x591040, CDECLCALL, uint16_t, sub_591040, (Ctx_591040 *ctx)) {
    uint32_t b, idx;

    if (ctx->f2 & 4) return 0;

    b = (uint32_t)ctx->f1;
    idx = ((b >> 1) & 0x1f) * 0x24 + (b & 1) * 0x351;
    if ((*(uint32_t *)(0xa55d74 + idx * 4) & 0xfff) != (uint32_t)ctx->f0) return 0;
    if (ctx->f3 == 0) return 0;

    b = (uint32_t)GAME_VAR(uint8_t, 0xa55c8a);
    if (b == 0x80) {
        uint32_t t, sh, ebp, ebx, edi;
        if (CALL_CDECL(0x59dca0, (uint32_t)ctx) == 0) return 0;
        t = ((uint32_t)GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3;
        sh = (uint32_t)ctx->f1 & 1;
        if (((t >> sh) & 1) == 0) {
            CALL_CDECL(0x5bf800, 0x6d);
            return 0x7f;
        }
        for (ebp = 0; ebp < 2; ebp++) {
            edi = ((uint32_t)ctx->f1 & 1) ^ (ebp == 0 ? 1u : 0u);
            for (ebx = 0; ebx <= 4; ebx++) {
                if (CALL_CDECL(0x59dc50, (uint32_t)ctx, edi, ebx) != 0) {
                    uint32_t arg1 = (((uint32_t)ctx->f1 & 1) << 15) | 8;
                    CALL_CDECL(0x5b9170, arg1, edi, ebx << 8, 0);
                    CALL_CDECL(0x577880, (uint32_t)ctx, edi, ebx);
                    return 0;
                }
            }
        }
        return 0;
    }
    if (b == 0x7f) {
        uint32_t ebx, ecx, sum, arg1, arg2, arg3;
        if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102) != 0) return 0x80;
        CALL_CDECL(0x5929d0);
        if (CALL_CDECL(0x5aa440, 0xe000e0) == 0) return 0x7f;
        sum = GAME_VAR(uint32_t, 0xa5504c) + GAME_VAR(uint32_t, 0xa55048);
        ebx = GAME_VAR(uint32_t, 0xa55044);
        ecx = ((sum & 0xff) << 8) | (ebx & 0xff);
        if (CALL_CDECL(0x57c1c0, (uint32_t)ctx, ecx) == 0) return 0x7f;
        if (CALL_CDECL(0x5aa480) == 0) return 0x7f;
        arg3 = ((uint32_t)GAME_VAR(uint8_t, 0xa5504c) << 8) | (uint32_t)GAME_VAR(uint8_t, 0xa55048);
        arg2 = (uint32_t)GAME_VAR(uint16_t, 0xa55044);
        arg1 = (((uint32_t)ctx->f1 & 1) << 15) | 8;
        CALL_CDECL(0x5b9170, arg1, arg2, arg3, 0);
        CALL_CDECL(0x577880, (uint32_t)ctx, ebx, sum);
        return 0;
    }
    return 0;
}
