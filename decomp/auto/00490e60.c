#include "../types/music.h"

/* Releases the DirectSound buffer, the audio reader and the stream buffer, then clears the flags. */
GAME_FN(0x490e60, THISCALL, uint32_t, Music_Close, (uint8_t *self)) {
    /* this is the virtual base at 0x6c; the complete object starts 0x6c earlier */
    Music *music = (Music *)(self - 0x6c);

    uint32_t base_offset = FIELD(uint32_t, music->vbtable, 4);
    void *base = (void *)(base_offset + (uint32_t)self - 0x5c);
    VCALL(base, MUSIC_STOP, 0);

    uint32_t dsound_buffer = music->dsound_buffer;
    if (dsound_buffer != 0) {
        uint32_t buffer_vtbl = FIELD(uint32_t, dsound_buffer, 0);
        /* the original passes the vtable pointer as the first argument here */
        CALL_THIS(FIELD(uint32_t, buffer_vtbl, 8), buffer_vtbl, dsound_buffer);
        music->dsound_buffer = 0;
    }
    uint32_t reader = music->reader;
    if (reader != 0) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, reader, 0), 0x04), reader);
        music->reader = 0;
    }
    StreamBuffer *stream = music->stream;
    if (stream != 0) {
        VCALL(stream, STREAMBUFFER_DELETE, 1);
        music->stream = 0;
    }
    music->prepared = 0;
    music->opened = 0;
    return 0;
}
