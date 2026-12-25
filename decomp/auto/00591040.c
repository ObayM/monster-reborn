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
    if ((*(uint32_t *)(Place_Card + idx * 4) & 0xfff) != (uint32_t)ctx->f0) return 0;
    if (ctx->f3 == 0) return 0;

    b = (uint32_t)GAME_VAR(uint8_t, Ask_RunStep);
    if (b == 0x80) {
        uint32_t t, sh, ebp, ebx, edi;
        if (CALL(Effect_CountTargets, (uint32_t)ctx) == 0) return 0;
        t = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3;
        sh = (uint32_t)ctx->f1 & 1;
        if (((t >> sh) & 1) == 0) {
            CALL(Dialog_SetText, 0x6d);
            return 0x7f;
        }
        for (ebp = 0; ebp < 2; ebp++) {
            edi = ((uint32_t)ctx->f1 & 1) ^ (ebp == 0 ? 1u : 0u);
            for (ebx = 0; ebx <= 4; ebx++) {
                if (CALL(Effect_IsTarget, (uint32_t)ctx, edi, ebx) != 0) {
                    uint32_t arg1 = (((uint32_t)ctx->f1 & 1) << 15) | 8;
                    CALL(Event_Post, arg1, edi, ebx << 8, 0);
                    CALL(Place_DestroyBy, (uint32_t)ctx, edi, ebx);
                    return 0;
                }
            }
        }
        return 0;
    }
    if (b == 0x7f) {
        uint32_t ebx, ecx, sum, arg1, arg2, arg3;
        if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102) != 0) return 0x80;
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xe000e0) == 0) return 0x7f;
        sum = GAME_VAR(uint32_t, Cursor_Index) + GAME_VAR(uint32_t, Cursor_Place);
        ebx = GAME_VAR(uint32_t, Cursor_Player);
        ecx = ((sum & 0xff) << 8) | (ebx & 0xff);
        if (CALL(Target_SkullLair, (uint32_t)ctx, ecx) == 0) return 0x7f;
        if (CALL(Pick_IsConfirmed) == 0) return 0x7f;
        arg3 = ((uint32_t)GAME_VAR(uint8_t, Cursor_Index) << 8) | (uint32_t)GAME_VAR(uint8_t, Cursor_Place);
        arg2 = (uint32_t)GAME_VAR(uint16_t, Cursor_Player);
        arg1 = (((uint32_t)ctx->f1 & 1) << 15) | 8;
        CALL(Event_Post, arg1, arg2, arg3, 0);
        CALL(Place_DestroyBy, (uint32_t)ctx, ebx, sum);
        return 0;
    }
    return 0;
}
