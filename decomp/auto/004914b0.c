#include "../types/audio_reader.h"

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

/* Runs the ACM conversion and fills silent audio when no destination bytes came out. */
GAME_FN(0x4914b0, THISCALL, uint32_t, AcmReader_Convert,
        (AcmReader *self, uint32_t source_data, uint32_t source_size, uint32_t dest_data, uint32_t dest_size))
{
    AcmStreamHeader header;
    uint32_t *word = (uint32_t *)&header;
    uint32_t i;

    for (i = 0; i < 0x15; i++) {
        word[i] = 0;
    }
    header.cbStruct = 0x54;
    header.pbSrc = source_data;
    header.cbSrcLength = source_size;
    header.pbDst = dest_data;
    header.cbDstLength = dest_size;

    if (CALL_STD(0x5cff1e, self->acm_stream, &header, 0) != 0) {
        WIN32(GetLastError);
        return 0;
    }
    if (CALL_STD(0x5cff18, self->acm_stream, &header, 4) != 0) {
        WIN32(GetLastError);
        return 0;
    }
    if (CALL_STD(0x5cff12, self->acm_stream, &header, 0) != 0) {
        WIN32(GetLastError);
        return 0;
    }

    uint32_t consumed = header.cbSrcLengthUsed - source_size;
    uint32_t *source = (uint32_t *)self->source;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, source, 0), 0x14), source, consumed);

    if (header.cbDstLengthUsed != 0) {
        return header.cbDstLengthUsed;
    }

    uint32_t silence = (self->format.bits == 8) ? 0x80 : 0;
    uint32_t fill = silence;
    fill |= fill << 8;
    fill |= fill << 16;

    uint32_t *out32 = (uint32_t *)dest_data;
    for (i = dest_size >> 2; i != 0; i--) {
        *out32++ = fill;
    }
    uint8_t *out8 = (uint8_t *)out32;
    for (i = dest_size & 3; i != 0; i--) {
        *out8++ = (uint8_t)silence;
    }
    return dest_size;
}
