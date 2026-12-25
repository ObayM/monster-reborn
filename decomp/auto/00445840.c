#include "../decomp.h"

/* builds a titled record from a game-image literal, feeds this context's entries to the log sink, and publishes flag 0x38 */
typedef struct SaveCtx SaveCtx;
struct SaveCtx {
    uint8_t pad00[0x1c];  /* 0x00 */
    int32_t count;        /* 0x1c */
    uint8_t pad20[0x18];  /* 0x20 */
    uint8_t flag38;       /* 0x38 */
};
_Static_assert(offsetof(SaveCtx, count) == 0x1c && offsetof(SaveCtx, flag38) == 0x38, "SaveCtx");

typedef struct StrBuf16 StrBuf16;
struct StrBuf16 {
    uint8_t  alloc;   /* 0x00 */
    uint8_t  pad[3];  /* 0x01 */
    uint32_t ptr;     /* 0x04 */
    uint32_t len;     /* 0x08 */
    uint32_t res;     /* 0x0c */
};
_Static_assert(offsetof(StrBuf16, ptr) == 4 && offsetof(StrBuf16, len) == 8 &&
               offsetof(StrBuf16, res) == 0xc, "StrBuf16");

GAME_FN(0x445840, THISCALL, uint32_t, Prize_SaveCards, (SaveCtx *self)) {
    uint32_t obj[2];
    StrBuf16 sb;
    const uint8_t *src = (const uint8_t *)STR(0x5ebac4, "Yu-Gi-Oh! Power of Chaos!!");
    uint32_t len = 0;
    uint32_t i;
    int32_t n;

    CALL(Mutex_Construct, obj);

    while (src[len] != 0) len++;

    sb.alloc = ORIG_STACK(uint8_t, 0x13);
    sb.pad[0] = 0; sb.pad[1] = 0; sb.pad[2] = 0;
    sb.ptr = 0;
    sb.len = 0;
    sb.res = 0;

    if ((uint8_t)CALL(String_Reserve, &sb, len, 1) != 0) {
        uint8_t *dst = (uint8_t *)sb.ptr;
        for (i = 0; i < len; i++) dst[i] = src[i];
        sb.len = len;
        dst[len] = 0;
    }

    CALL(Mutex_CreateAndWait, obj, (uint32_t)sb.alloc, sb.ptr, sb.len, sb.res);

    CALL(Save_Reload);

    n = self->count;
    i = 0;
    while ((int32_t)i < n) {
        uint16_t w = *(const uint16_t *)((const uint8_t *)self + 0x20 + i * 4);
        uint32_t arg = ((uint32_t)n & 0xffff0000u) | (uint32_t)w;
        CALL(Trunk_AddCard, arg);
        n = self->count;
        i++;
    }

    Prize_DryCount = self->flag38;
    CALL_CDECL(0x5be090);
    CALL_THIS(0x54d660, obj);
    return CALL(Mutex_Destruct, obj);
}
