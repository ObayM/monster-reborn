#include "../types/audio_reader.h"

/* turns milliseconds of output audio into bytes through the output format's rate */
GAME_FN(0x491920, THISCALL, int32_t, AcmReader_MsToBytes, (uint8_t *self, int32_t ms)) {
    /* the methods get the virtual base at the end of the reader as this, so the fields sit below it */
    AcmReader *reader = (AcmReader *)(self - *(uint32_t *)(self - 4) - offsetof(AcmReader, base_vtbl));
    return (int32_t)(ms / 1000 * reader->format.bytes_per_second);
}
