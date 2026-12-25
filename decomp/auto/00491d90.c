#include "../types/audio_reader.h"

/* the address of a COM object's method, slot bytes into its table */
static inline uint32_t Method(uint32_t object, uint32_t slot) {
    return FIELD(uint32_t, FIELD(uint32_t, object, 0), slot);
}

/* reads from the DirectShow streams and, at end of data, restarts from the beginning when looping */
GAME_FN(0x491d90, THISCALL, uint32_t, DShowReader_Read, (uint32_t self, uint32_t buffer, uint32_t size)) {
    /* the reader methods get the virtual base's address as this; the fields sit before it, so step
     * back to the start of the whole object */
    DShowReader *reader = (DShowReader *)(self - FIELD(uint32_t, self, -4) - 0x3c);

    uint32_t audio = reader->audio_data;
    uint32_t table = FIELD(uint32_t, audio, 0);
    /* SetBuffer */
    CALL_THIS(FIELD(uint32_t, table, 0x0c), table, audio, size, buffer, 0);

    uint32_t sample = reader->com_24;
    /* Update */
    uint32_t status = CALL_STD(Method(sample, 0x18), sample, 0, 0, 0, 0);

    if (status == 0x40003) {
        if (reader->looping) {
            uint32_t stream = reader->stream_1c;
            table = FIELD(uint32_t, stream, 0);
            /* Seek to the start */
            CALL_THIS(FIELD(uint32_t, table, 0x28), table, stream, 0, 0);

            uint32_t base = FIELD(uint32_t, reader->vbtable, 4);
            return VCALL((uint8_t *)reader + base, READER_READ, buffer, size);
        }
    } else if ((int32_t)status >= 0) {
        audio = reader->audio_data;
        table = FIELD(uint32_t, audio, 0);
        /* GetInfo writes the number of bytes read over the first argument */
        CALL_THIS(FIELD(uint32_t, table, 0x10), table, audio, 0, 0, &buffer);
        return buffer;
    } else {
        uint32_t stream = reader->stream_1c;
        CALL_STD(Method(stream, 0x1c), stream, 0);
    }

    return 0;
}
