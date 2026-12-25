#include "../decomp.h"

/* Converts the first two arguments, formats the result, and copies the generated text to the caller's buffer. */
typedef struct FormatOut FormatOut;
struct FormatOut {
    uint16_t w;      /* 0x00 */
    uint8_t b;       /* 0x02 */
    uint8_t pad;     /* 0x03 */
    char text[24];   /* 0x04 */
};
_Static_assert(offsetof(FormatOut, w) == 0 && offsetof(FormatOut, b) == 2 &&
               offsetof(FormatOut, text) == 4 && sizeof(FormatOut) == 28, "FormatOut");

typedef struct FormatResult FormatResult;
struct FormatResult {
    uint32_t f0; /* 0x00 */
    uint32_t f4; /* 0x04 */
    uint32_t f8; /* 0x08 */
    uint32_t fc; /* 0x0c */
};
_Static_assert(offsetof(FormatResult, f0) == 0 && offsetof(FormatResult, f4) == 4 &&
               offsetof(FormatResult, f8) == 8 && offsetof(FormatResult, fc) == 0xc,
               "FormatResult");

GAME_FN(0x5cd3dc, CDECLCALL, uint32_t, Float_ToDigitsRecord,
        (uint32_t param1, uint32_t param2, uint32_t param3, uint32_t param4)) {
    uint8_t inbuf[10];
    FormatOut out;
    FormatResult *retp;
    uint32_t d0, d1, d2;
    uint32_t result;
    uint32_t dst;

    CALL(Float_DoubleToExtended, (uint32_t)inbuf, (uint32_t)STACK_ARGS(uint32_t, 0));

    d0 = (uint32_t)inbuf[0] | ((uint32_t)inbuf[1] << 8) |
         ((uint32_t)inbuf[2] << 16) | ((uint32_t)inbuf[3] << 24);
    d1 = (uint32_t)inbuf[4] | ((uint32_t)inbuf[5] << 8) |
         ((uint32_t)inbuf[6] << 16) | ((uint32_t)inbuf[7] << 24);
    d2 = (uint32_t)inbuf[8] | ((uint32_t)inbuf[9] << 8);

    result = CALL(Float_ExtendedToDigits, d0, d1, d2, 0x11, 0, (uint32_t)&out);

    retp = (FormatResult *)param3;
    dst = param4;

    retp->f8 = result;
    retp->f0 = (uint32_t)(int32_t)(int8_t)out.b;
    retp->f4 = (uint32_t)(int32_t)(int16_t)out.w;

    CALL(Crt_StrCopy, dst, (uint32_t)&out.text[0]);
    retp->fc = dst;

    return param3;
}
