#include "../types/audio_reader.h"

/* reads from the DirectShow streams and, at end of data, restarts from the beginning when looping */
GAME_FN(0x491d90, THISCALL, uint32_t, DShowReader_Read, (uint32_t self, uint32_t arg1, uint32_t arg2))
{
    /* the reader methods get the virtual base's address as this; the fields sit before it, so step
     * back to the start of the whole object */
    DShowReader *reader = (DShowReader *)(uintptr_t)(self - *(uint32_t *)(self - 4) - 0x3c);

    uint32_t audio = reader->audio_data;
    uint32_t vtbl = *(uint32_t *)audio;
    CALL_THIS(*(uint32_t *)(vtbl + 0x0c), vtbl, audio, arg2, arg1, 0);

    uint32_t com = reader->com_24;
    vtbl = *(uint32_t *)com;
    uint32_t r = CALL_STD(*(uint32_t *)(vtbl + 0x18), com, 0, 0, 0, 0);

    if (r == 0x40003) {
        if (reader->looping) {
            uint32_t stream = reader->stream_1c;
            vtbl = *(uint32_t *)stream;
            CALL_THIS(*(uint32_t *)(vtbl + 0x28), vtbl, stream, 0, 0);

            uint32_t base = *(uint32_t *)(reader->vbtable + 4);
            return VCALL((uint8_t *)(uintptr_t)reader + base, READER_READ, arg1, arg2);
        }
    } else if ((int32_t)r >= 0) {
        audio = reader->audio_data;
        vtbl = *(uint32_t *)audio;
        CALL_THIS(*(uint32_t *)(vtbl + 0x10), vtbl, audio, 0, 0, &arg1);
        return arg1;
    } else {
        uint32_t stream = reader->stream_1c;
        vtbl = *(uint32_t *)stream;
        CALL_STD(*(uint32_t *)(vtbl + 0x1c), stream, 0);
    }

    return 0;
}
