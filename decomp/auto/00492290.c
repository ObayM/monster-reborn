#include "../types/audio_reader.h"

/* reads from the WavFile: vtable slot 0xc(buf,count); on a short result with looping set, calls slot 0x10 and retries for the remainder */
GAME_FN(0x492290, THISCALL, int32_t, PcmReader_Read, (uint8_t *self, uint32_t buf, uint32_t count)) {
    if (count == 0 || buf == 0) {
        return 0;
    }
    PcmReader *reader = (PcmReader *)(self - 0x18);
    uint32_t done = VCALL(reader->source, 0xc, buf, count);
    if (done == count || reader->looping == 0) {
        return (int32_t)done;
    }
    VCALL(reader->source, 0x10);
    done += VCALL(reader->source, 0xc, done + buf, count - done);
    return (int32_t)done;
}
