#include "../decomp.h"

typedef struct {
    uint32_t cbStruct;        /* 0x00 */
    uint32_t fdwStatus;       /* 0x04 */
    uint32_t dwUser;          /* 0x08 */
    uint32_t pbSrc;           /* 0x0c */
    uint32_t cbSrcLength;     /* 0x10 */
    uint32_t cbSrcLengthUsed; /* 0x14 */
    uint32_t dwSrcUser;       /* 0x18 */
    uint32_t pbDst;           /* 0x1c */
    uint32_t cbDstLength;     /* 0x20 */
    uint32_t cbDstLengthUsed; /* 0x24 */
    uint32_t dwDstUser;       /* 0x28 */
    uint32_t dwReserved[10];  /* 0x2c */
} AcmStreamHeader;

_Static_assert(sizeof(AcmStreamHeader) == 0x54, "AcmStreamHeader size");
_Static_assert(offsetof(AcmStreamHeader, cbStruct) == 0x00, "cbStruct");
_Static_assert(offsetof(AcmStreamHeader, pbSrc) == 0x0c, "pbSrc");
_Static_assert(offsetof(AcmStreamHeader, cbSrcLength) == 0x10, "cbSrcLength");
_Static_assert(offsetof(AcmStreamHeader, cbSrcLengthUsed) == 0x14, "cbSrcLengthUsed");
_Static_assert(offsetof(AcmStreamHeader, pbDst) == 0x1c, "pbDst");
_Static_assert(offsetof(AcmStreamHeader, cbDstLength) == 0x20, "cbDstLength");
_Static_assert(offsetof(AcmStreamHeader, cbDstLengthUsed) == 0x24, "cbDstLengthUsed");

/* Runs an ACM stream conversion and fills silent audio when no destination bytes were produced. */
GAME_FN(0x4914b0, THISCALL, uint32_t, AcmStream_Convert_4914b0,
        (uint8_t *self, uint32_t pbSrc, uint32_t cbSrcLength, uint32_t pbDst, uint32_t cbDstLength))
{
    AcmStreamHeader hdr;
    uint32_t *p = (uint32_t *)&hdr;
    uint32_t i;

    for (i = 0; i < 0x15; i++) {
        p[i] = 0;
    }
    hdr.cbStruct = 0x54;
    hdr.pbSrc = pbSrc;
    hdr.cbSrcLength = cbSrcLength;
    hdr.pbDst = pbDst;
    hdr.cbDstLength = cbDstLength;

    if (CALL_STD(0x5cff1e, FIELD(uint32_t, self, 0x1c), &hdr, 0) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1b0));
        return 0;
    }

    if (CALL_STD(0x5cff18, FIELD(uint32_t, self, 0x1c), &hdr, 4) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1b0));
        return 0;
    }

    if (CALL_STD(0x5cff12, FIELD(uint32_t, self, 0x1c), &hdr, 0) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1b0));
        return 0;
    }

    {
        uint32_t *obj = (uint32_t *)FIELD(uint32_t, self, 0x34);
        uint32_t *vtbl = (uint32_t *)*obj;
        uint32_t delta = hdr.cbSrcLengthUsed - cbSrcLength;
        CALL_THIS(vtbl[5], obj, delta);
    }

    if (hdr.cbDstLengthUsed != 0) {
        return hdr.cbDstLengthUsed;
    }

    {
        uint32_t fill = (FIELD(uint16_t, self, 0x16) == 8) ? 0x80u : 0u;
        uint32_t dword_val = fill;
        uint32_t *dst32 = (uint32_t *)pbDst;
        uint8_t *dst8;

        dword_val |= dword_val << 8;
        dword_val |= dword_val << 16;

        for (i = cbDstLength >> 2; i != 0; i--) {
            *dst32++ = dword_val;
        }
        dst8 = (uint8_t *)dst32;
        for (i = cbDstLength & 3; i != 0; i--) {
            *dst8++ = (uint8_t)fill;
        }
        return cbDstLength;
    }
}
