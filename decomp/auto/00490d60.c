#include "../types/audio_reader.h"
#include "../types/music.h"

enum { DSBUFFER_GET_CURRENT_POSITION = 0x10 };
/* a method of a DirectSound COM object */
#define COM_CALL(object, slot, ...) CALL_STD(FIELD(uint32_t, FIELD(uint32_t, object, 0), slot), object, ##__VA_ARGS__)

/* what it keeps on the original's stack */
typedef struct CursorFrame {
    uint8_t unused[0xc];
    uint32_t filled_to;         /* 0x0c  first the write cursor, then where the stream fills next */
    uint32_t play;              /* 0x10 */
} CursorFrame;

/* How far into the track what's heard is, in milliseconds. self is the Music's second base */
GAME_FN(0x490d60, THISCALL, int32_t, Music_GetPositionMs, (uint8_t *self)) {
    Music *music = (Music *)(self - 0x6c);
    CursorFrame *cursors = (CursorFrame *)(uintptr_t)guest_frame();

    if (music->dsound_buffer != 0) {
        COM_CALL(music->dsound_buffer, DSBUFFER_GET_CURRENT_POSITION, &cursors->play, &cursors->filled_to);
        uint32_t filled_to = VCALL(music->stream, STREAMBUFFER_GET_OFFSET);
        uint32_t play = cursors->play;
        uint32_t bytes_played = music->bytes_played;
        cursors->filled_to = filled_to;

        /* what is in the buffer and hasn't been heard yet */
        uint32_t waiting;
        if (filled_to < play) {
            waiting = VCALL(music->stream, STREAMBUFFER_GET_SIZE) + (filled_to - play);
        } else if (filled_to > play) {
            waiting = filled_to - play;
        } else {
            if (music->prepared == 0) return music->start_ms;
            waiting = VCALL(music->stream, STREAMBUFFER_GET_SIZE);
        }

        uint32_t start = VCALL(music->reader, READER_MS_TO_BYTES, music->start_ms);
        uint32_t position = (start + (bytes_played - waiting)) % music->total_size;
        void *interface = (void *)(FIELD(uint32_t, music->vbtable, 4) + (uint32_t)music + 0x10);
        WaveFormat *format = (WaveFormat *)VCALL(interface, MUSIC_GET_FORMAT);
        if (format && format->bytes_per_second != 0) {
            return WIN32(MulDiv, position, 1000, format->bytes_per_second);
        }
    }
    return music->start_ms;
}
