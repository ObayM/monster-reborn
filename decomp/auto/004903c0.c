#include "../types/audio_reader.h"
#include "../types/music.h"

enum { DSBUFFER_PLAY = 0x30, DSBUFFER_SET_CURRENT_POSITION = 0x34, DSBUFFER_STOP = 0x48 };
enum { THREAD_IS_RUNNING = 0x14, THREAD_SLEEP = 0x1c };
/* a method of a DirectSound COM object */
#define COM_CALL(object, slot, ...) CALL_STD(FIELD(uint32_t, FIELD(uint32_t, object, 0), slot), object, ##__VA_ARGS__)

/* the second, virtual base of a Music: what the rest of the game calls through */
static inline void *Music_Interface(Music *self) {
    return (void *)(*(uint32_t *)(self->vbtable + 4) + (uint32_t)self + 0x10);
}

static inline uint8_t Music_Running(Music *self) { return VCALL(self, THREAD_IS_RUNNING); }

static inline int32_t Music_TimeLeft(Music *self, uint32_t duration) {
    return duration - VCALL(Music_Interface(self), MUSIC_GET_POSITION_MS);
}

/* The music thread's work: fills the buffer, starts it, keeps it filled and waits for the end */
GAME_FN(0x4903c0, THISCALL, void, Music_ServiceBuffer, (Music *self)) {
    if (self->opened == 0) {
        WIN32(SetEvent, self->event);
        return;
    }

    if (self->prepared == 0) {
        if (CALL(Music_CreateBuffers, self) != 0) {
            uint32_t event = self->event;
            self->opened = 0;
            WIN32(SetEvent, event);
            return;
        }

        uint32_t start = VCALL(self->reader, READER_MS_TO_BYTES, self->start_ms);
        if (self->dsound_buffer != 0 && self->stream != NULL) {
            COM_CALL(self->dsound_buffer, DSBUFFER_SET_CURRENT_POSITION, 0);
            self->last_cursor = 0;
            /* seven eighths of the buffer */
            uint32_t chunk = ((VCALL(self->stream, STREAMBUFFER_GET_SIZE) >> 3) * 7) & 0xfffffffc;
            VCALL(self->stream, STREAMBUFFER_REWIND, start);
            uint32_t filled = VCALL(self->stream, STREAMBUFFER_FILL, chunk);
            self->bytes_played += filled;
            if (chunk != filled) {
                uint32_t more = VCALL(self->stream, STREAMBUFFER_FILL, 0);
                self->bytes_played += more;
            }
        }
    }

    WIN32(SetEvent, self->event);
    COM_CALL(self->dsound_buffer, DSBUFFER_PLAY, 0, 0, 1);      /* 1: around and around */

    uint32_t duration = VCALL(Music_Interface(self), MUSIC_GET_DURATION_MS);
    for (uint8_t running = Music_Running(self); running; running = Music_Running(self)) {
        uint32_t filled = CALL(Music_CountPlayed, self);
        int32_t left = Music_TimeLeft(self, duration);
        if (left < -200 || left > 200 || filled != 1) continue;

        for (;;) {
            left = Music_TimeLeft(self, duration);
            if (left < -100 || left > 100) {
                VCALL(self, THREAD_SLEEP, 20);
                continue;
            }
            break;
        }
        COM_CALL(self->dsound_buffer, DSBUFFER_STOP);
        while (Music_Running(self)) VCALL(self, THREAD_SLEEP, 20);
        self->prepared = 1;
        return;
    }

    COM_CALL(self->dsound_buffer, DSBUFFER_STOP);
    self->prepared = 1;
}
