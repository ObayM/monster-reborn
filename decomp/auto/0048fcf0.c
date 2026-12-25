#include "../types/music.h"
#include "../pixels.h"

enum { DSBUFFER_LOCK = 0x2c, DSBUFFER_STOP = 0x48, DSBUFFER_UNLOCK = 0x4c, DSBUFFER_RESTORE = 0x50 };
#define DSERR_BUFFERLOST 0x88780096u
/* a method of a DirectSound COM object */
#define COM_CALL(object, slot, ...) CALL_STD(FIELD(uint32_t, FIELD(uint32_t, object, 0), slot), object, ##__VA_ARGS__)

/* what it keeps on the original's stack */
typedef struct LockFrame {
    uint32_t unused;
    uint32_t bytes;             /* 0x04 */
    uint32_t data;              /* 0x08 */
} LockFrame;

static inline void Bytes_Clear(uint8_t *data, uint32_t count) {
    uint32_t *word = (uint32_t *)data;
    for (uint32_t i = count >> 2; i != 0; i--) *word++ = 0;
    uint8_t *byte = (uint8_t *)word;
    for (uint32_t i = count & 3; i != 0; i--) *byte++ = 0;
}

/* Writes silence over the whole buffer. 0 is fine, 1 it can't be locked, 2 it can't be unlocked */
GAME_FN(0x48fcf0, THISCALL, uint32_t, StreamBuffer_Silence, (StreamBuffer *self)) {
    volatile LockFrame *lock = (volatile LockFrame *)(uintptr_t)guest_frame();

    lock->data = 0;
    uint32_t buffer = self->buffer;
    uint32_t size = self->size;
    lock->bytes = 0;
    int32_t result = COM_CALL(buffer, DSBUFFER_LOCK, 0, size, &lock->data, &lock->bytes, 0, 0, 0);
    if ((uint32_t)result == DSERR_BUFFERLOST) {
        CALL(DirectSound_IsReady, self->device);
        COM_CALL(self->buffer, DSBUFFER_RESTORE);
        result = COM_CALL(self->buffer, DSBUFFER_LOCK, 0, self->size, &lock->data, &lock->bytes, 0, 0, 0);
    }
    if (result < 0) {
        COM_CALL(self->buffer, DSBUFFER_STOP);
        return 1;
    }

    uint32_t count = lock->bytes;
    uint32_t data = lock->data;
    Bytes_Clear((uint8_t *)(uintptr_t)data, count);
    buffer = self->buffer;
    count = lock->bytes;
    data = lock->data;
    result = COM_CALL(buffer, DSBUFFER_UNLOCK, data, count, 0, 0);
    return result >= 0 ? 0 : 2;
}
