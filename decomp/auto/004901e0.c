#include "../types/music.h"
#include "../types/win_app.h"

/* creates the stream buffer and the DirectSound buffer for this music, then applies its volume under the lock */
GAME_FN(0x4901e0, THISCALL, uint32_t, Music_CreateBuffers, (Music *self)) {
    self->stream = (StreamBuffer *)CALL(StreamBuffer_Create, self->device, self->reader);
    if (self->stream == NULL) {
        return 1;
    }
    self->dsound_buffer = VCALL(self->stream, STREAMBUFFER_CREATE_BUFFER, self->buffer_ms);
    if (self->dsound_buffer == 0) {
        return 2;
    }
    uint32_t buffer = self->dsound_buffer;
    CALL_STD(((uint32_t *)*(uint32_t *)buffer)[1], buffer);
    uint32_t volume = self->volume;
    CALL(Lockable_Enter, (Lockable *)ADDR(MusicLock));
    uint8_t *base = (uint8_t *)self + 0x10 + *(uint32_t *)(self->vbtable + 4);
    VCALL(base, MUSIC_SET_VOLUME, volume);
    CALL(Lockable_Leave, (Lockable *)ADDR(MusicLock));
    self->unknown_14 = 0;
    return 0;
}
