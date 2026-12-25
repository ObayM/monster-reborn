#include "../types/audio_reader.h"

/* turns bytes of source audio into milliseconds through the source format's rate */
GAME_FN(0x491950, THISCALL, uint64_t, AcmReader_BytesToMs, (uint8_t *self, uint32_t bytes)) {
    /* the methods get the virtual base at the end of the reader as this, so the fields sit below it */
    AcmReader *reader = (AcmReader *)(self - *(uint32_t *)(self - 4) - offsetof(AcmReader, base_vtbl));
    uint32_t per_second = reader->source_format->bytes_per_second;
    return (uint64_t)bytes * 1000 / per_second;
}
