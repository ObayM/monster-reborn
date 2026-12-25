#include "../types/music.h"

#define VT_(o, off) (((uint32_t *)*(uint32_t **)(o))[(off) / 4])

/* refills the stream buffer with the bytes that played since the last check, under the music lock */
GAME_FN(0x490260, THISCALL, uint32_t, Music_CountPlayed, (Music *self)) {
    uint32_t cursors[3];
    CALL(Lockable_Enter, ADDR(MusicLock));
    uint32_t dsound = self->dsound_buffer;
    uint32_t vtbl = FIELD(uint32_t, dsound, 0);
    CALL_THIS(VT_(dsound, 0x10), vtbl, dsound, &cursors[0], &cursors[1]);
    uint32_t last = self->last_cursor;
    uint32_t play_cursor = cursors[0];
    uint32_t write_cursor = cursors[1];
    uint32_t fill = write_cursor;
    if (fill == last) {
        CALL(Lockable_Leave, ADDR(MusicLock));
        VCALL(self, 0x1c, 0x14);
        return 0;
    }
    if (fill > last) {
        fill -= last;
    } else {
        uint32_t size = VCALL(self->stream, STREAMBUFFER_GET_SIZE);
        fill = size + (write_cursor - self->last_cursor);
    }

    if (play_cursor < VCALL(self->stream, STREAMBUFFER_GET_OFFSET)) {
        StreamBuffer *stream = self->stream;
        cursors[2] = (uint32_t)stream;
        uint32_t buf_offset = VCALL(stream, STREAMBUFFER_GET_OFFSET);
        uint32_t buf_size = VCALL(stream, STREAMBUFFER_GET_SIZE);
        if (buf_offset + fill > buf_size + play_cursor) {
            uint32_t ahead = play_cursor - VCALL(self->stream, STREAMBUFFER_GET_OFFSET);
            uint32_t size = VCALL(self->stream, STREAMBUFFER_GET_SIZE);
            fill = size + ahead;
        }
    }
    if (play_cursor >= VCALL(self->stream, STREAMBUFFER_GET_OFFSET)) {
        if (VCALL(self->stream, STREAMBUFFER_GET_OFFSET) + fill > play_cursor) {
            fill = play_cursor - VCALL(self->stream, STREAMBUFFER_GET_OFFSET);
        }
    }

    uint32_t base = FIELD(uint32_t, self->vbtable, 0x4) + (uint32_t)self + 0x10;
    fill &= 0xfffffffc;
    uint32_t format = VCALL(base, MUSIC_GET_FORMAT);
    if (fill < (FIELD(uint32_t, format, 8) >> 1)) {
        CALL(Lockable_Leave, ADDR(MusicLock));
        VCALL(self, 0x1c, 0x14);
        return 0;
    }
    self->last_cursor = write_cursor;
    uint32_t filled = VCALL(self->stream, STREAMBUFFER_FILL, fill);
    self->bytes_played += filled;
    CALL(Lockable_Leave, ADDR(MusicLock));
    return filled == 0 && self->looping == 0;
}
