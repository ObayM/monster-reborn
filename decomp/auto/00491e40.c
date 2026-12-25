#include "../types/audio_reader.h"

/* asks the media position object for the current position and returns it divided by 10000 */
GAME_FN(0x491e40, THISCALL, uint32_t, DShowReader_GetDurationMs, (uint8_t *self)) {
    DShowReader *reader = (DShowReader *)(self - *(uint32_t *)(uintptr_t)(self - 4) - 0x3c);
    uint32_t position = reader->stream_1c;

    if (position == 0)
        return 0;

    uint32_t buf[2];
    uint32_t vtbl = *(uint32_t *)position;
    if ((int32_t)CALL_STD(*(uint32_t *)(uintptr_t)(vtbl + 0x24), position, (uint32_t)(uintptr_t)buf) < 0)
        return 0;

    return CALL(Crt_DivideI64, buf[0], buf[1], 0x2710, 0);
}
