#include "../types/music.h"

/* Locks the DirectSound buffer around the reader callback, restoring the buffer if it was lost. */
GAME_FN(0x48fdc0, THISCALL, uint32_t, StreamBuffer_Fill, (StreamBuffer *self, uint32_t count)) {
    /* the original reuses its ecx slot and the argument's slot for Lock's two outputs */
    uint32_t data_out = (uint32_t)self;
    uint32_t *data_slot = &data_out;
    uint32_t *bytes_slot = &count;

    uint32_t want = count;
    uint32_t offset = self->offset;
    want += self->pending;
    uint32_t size = self->size;
    self->pending = 0;
    uint32_t end = offset + want;
    if (end > size) {
        size -= offset;
        want -= size;
        self->pending = want;
        want = size;
    }

    uint32_t buffer = self->buffer;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, buffer, 0), 0x2c);
    uint32_t hr = CALL_STD(fn, buffer, offset, want,
                           (uint32_t)data_slot, (uint32_t)bytes_slot, 0, 0, 0);

    if (hr == 0x88780096) {       /* DSERR_BUFFERLOST */
        CALL(DirectSound_IsReady, self->device);

        buffer = self->buffer;
        fn = FIELD(uint32_t, FIELD(uint32_t, buffer, 0), 0x50);
        CALL_STD(fn, buffer);

        buffer = self->buffer;
        offset = self->offset;
        fn = FIELD(uint32_t, FIELD(uint32_t, buffer, 0), 0x2c);
        hr = CALL_STD(fn, buffer, offset, want,
                      (uint32_t)data_slot, (uint32_t)bytes_slot, 0, 0, 0);
    }

    if ((int32_t)hr < 0) {
        buffer = self->buffer;
        fn = FIELD(uint32_t, FIELD(uint32_t, buffer, 0), 0x48);
        CALL_STD(fn, buffer);
        return 8;
    }

    uint32_t data = *data_slot;
    uint32_t bytes = *bytes_slot;
    uint32_t reader = self->reader;
    fn = FIELD(uint32_t, FIELD(uint32_t, reader, 0), 0x0c);
    uint32_t processed = CALL_THIS(fn, reader, data, bytes);

    uint32_t unlock_data = *data_slot;
    uint32_t unlock_bytes = *bytes_slot;
    buffer = self->buffer;
    fn = FIELD(uint32_t, FIELD(uint32_t, buffer, 0), 0x4c);
    hr = CALL_STD(fn, buffer, unlock_data, unlock_bytes, 0, 0);

    if ((int32_t)hr < 0) {
        return 10;
    }

    uint32_t sum = processed + self->offset;
    uint32_t remainder = sum % self->size;
    self->offset = remainder;
    if (processed < want) {
        self->pending = want - processed;
    }
    return processed;
}
