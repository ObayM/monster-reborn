#include "../types/audio_reader.h"

/* computes the converted output size of an audio block through the ACM stream */
GAME_FN(0x4918b0, THISCALL, uint32_t, AcmReader_SecondsToBytes, (uint8_t *self, uint32_t seconds)) {
    /* the methods get the virtual base at the end of the reader as this, so the fields sit below it */
    AcmReader *reader = (AcmReader *)(self - *(uint32_t *)(self - 4) - offsetof(AcmReader, base_vtbl));
    uint32_t out;

    if (CALL_STD(0x5cff00, reader->acm_stream, reader->format.block_align * reader->format.samples_per_second * seconds, &seconds, 1) != 0)
        return 0;
    if (CALL_STD(0x5cff00, reader->acm_stream, seconds, &out, 0) != 0)
        return 0;
    return out;
}
