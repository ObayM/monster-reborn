#include "../decomp.h"

typedef struct {
    uint16_t w0;        /* 0x00 */
    uint16_t w2;        /* 0x02 */
    uint16_t w4;        /* 0x04 */
    uint8_t rest[0x0e]; /* 0x06 */
} Buf_57ef90;
_Static_assert(offsetof(Buf_57ef90, w0) == 0 && offsetof(Buf_57ef90, w2) == 2 && offsetof(Buf_57ef90, w4) == 4, "Buf_57ef90");
_Static_assert(sizeof(Buf_57ef90) == 0x14, "Buf_57ef90 size");

/* builds a 20-byte record from param_1 and checks it against table-driven entries */
GAME_FN(0x57ef90, CDECLCALL, uint32_t, sub_57ef90, (uint32_t param_1, uint32_t param_2)) {
    Buf_57ef90 buf = {0};
    CALL_CDECL(0x5bde10, (uint32_t *)&buf, (uint32_t *)param_1, 0x14u);

    uint32_t idx = param_2 & 1u;
    uint16_t oldbit = (uint16_t)(buf.w2 & 1u);
    buf.w2 = (uint16_t)(buf.w2 ^ (uint16_t)((param_2 ^ (uint32_t)oldbit) & 1u));

    uint32_t edi = idx * 0xd44u;
    uint32_t base1 = 0xa55d74u + edi;

    for (uint32_t i = 0; i < 10; i++) {
        const uint32_t *ep = (const uint32_t *)(base1 + i * 0x90u);
        uint32_t entry = *ep;
        if ((entry & 0xfffu) != 0) {
            uint16_t oldw2 = buf.w2;
            buf.w2 = (uint16_t)((oldw2 & 0xffc1u) | ((i & 0x1fu) << 1));
            buf.w0 = (uint16_t)(entry & 0xfffu);
            uint32_t comp = ((((entry >> 12) & 1u) + 2u * ((entry >> 24) & 0x7fu)) << 5);
            uint16_t oldw4 = buf.w4;
            uint8_t flag = *(const uint8_t *)(base1 + i * 0x90u + 6u);
            buf.w4 = (uint16_t)(oldw4 ^ ((comp ^ (uint32_t)oldw4) & 0x1fe0u));

            uint32_t r;
            if ((flag & 2u) != 0) {
                r = CALL_CDECL(0x57e490, (uint16_t *)&buf, param_1);
            } else {
                r = CALL_CDECL(0x57e650, (uint16_t *)&buf, param_1);
            }
            if (r != 0) return 1;
        }
    }

    if (param_2 != (uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1u)) return 0;

    const uint8_t *countp = (const uint8_t *)(0xa55d68u + edi);
    uint32_t count = (uint32_t)*countp;
    if (count == 0) return 0;

    const uint32_t *ep2 = (const uint32_t *)(0xa56434u + edi);
    uint32_t j = 0;
    do {
        uint32_t entry = *ep2;
        uint32_t oldw2 = buf.w2;
        buf.w2 = (uint16_t)((oldw2 & 0xffd7u) | 0x16u);
        buf.w0 = (uint16_t)(entry & 0xfffu);
        uint32_t comp = ((((entry >> 12) & 1u) + 2u * ((entry >> 24) & 0x7fu)) << 5);
        uint16_t oldw4 = buf.w4;
        buf.w4 = (uint16_t)(oldw4 ^ ((comp ^ (uint32_t)oldw4) & 0x1fe0u));

        uint32_t r = CALL_CDECL(0x57e650, (uint16_t *)&buf, param_1);
        if (r != 0) return 1;

        j++;
        ep2++;
        count = (uint32_t)*countp;
    } while ((int32_t)j < (int32_t)count);

    return 0;
}
