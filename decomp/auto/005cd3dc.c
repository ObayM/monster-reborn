#include "../decomp.h"

/* Converts the first two arguments to an 80-bit float, formats it into digits, and records
 * sign, decimal point, the format result and the text pointer for the caller. */

/* the 10-byte 80-bit float the conversion writes, on little-endian x86 */
typedef struct ExtFloat ExtFloat;
struct ExtFloat {
    uint32_t mantLo;  /* 0x00 */
    uint32_t mantHi;  /* 0x04 */
    uint16_t expSign; /* 0x08 */
};

typedef struct FormatOut FormatOut;
struct FormatOut {
    uint16_t decpt;  /* 0x00 */
    uint8_t sign;    /* 0x02 */
    uint8_t pad;     /* 0x03 */
    char text[24];   /* 0x04 */
};
_Static_assert(offsetof(FormatOut, decpt) == 0 && offsetof(FormatOut, sign) == 2 &&
               offsetof(FormatOut, text) == 4 && sizeof(FormatOut) == 28, "FormatOut");

typedef struct FormatResult FormatResult;
struct FormatResult {
    int32_t sign;    /* 0x00 */
    int32_t decpt;   /* 0x04 */
    uint32_t result; /* 0x08 */
    uint32_t text;   /* 0x0c */
};
_Static_assert(offsetof(FormatResult, sign) == 0 && offsetof(FormatResult, decpt) == 4 &&
               offsetof(FormatResult, result) == 8 && offsetof(FormatResult, text) == 0xc,
               "FormatResult");

GAME_FN(0x5cd3dc, CDECLCALL, uint32_t, Float_ToDigitsRecord,
        (uint32_t valueLo, uint32_t valueHi, uint32_t resultOut, uint32_t textOut)) {
    ExtFloat extended;
    FormatOut out;

    CALL(Float_DoubleToExtended, &extended, STACK_ARGS(uint32_t, 0));

    FormatResult *record = (FormatResult *)resultOut;
    record->result = CALL(Float_ExtendedToDigits, extended.mantLo, extended.mantHi,
                          extended.expSign, 0x11, 0, &out);
    record->sign = (int8_t)out.sign;
    record->decpt = (int16_t)out.decpt;

    CALL(Crt_StrCopy, textOut, out.text);
    record->text = textOut;

    return resultOut;
}
