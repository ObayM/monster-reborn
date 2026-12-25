/* Looping DirectSound buffer fed by a reader */
#include "../types/direct_input.h"
#include "../types/music.h"
#include "../pixels.h"

/* allocates a stream buffer, and on the first user also (re)creates the shared DirectSound object */
GAME_FN(0x48fb00, CDECLCALL, uint32_t, StreamBuffer_Create, (uint32_t device, uint32_t reader)) {
    StreamBuffer *stream = (StreamBuffer *)CALL(Mem_Alloc, sizeof(StreamBuffer));
    if (stream == NULL) {
        return 0;
    }
    stream->device = device;
    stream->buffer = 0;
    stream->reader = reader;
    stream->vtbl = ADDR(StreamBuffer_Vtable);

    if (DirectSound_Users++ == 0) {
        uint8_t owned = DirectSound_Owned;
        DirectSound_Owned = 0;
        if (owned != 0) {
            DirectSound *old = (DirectSound *)DirectSound_Object;
            DirectSound_Object = 0;
            if (old != NULL) {
                uint32_t *vtbl = (uint32_t *)old->vtbl;
                CALL_THIS(vtbl[1], old, 1);
            }
        } else {
            DirectSound_Object = 0;
        }
        uint32_t sound = CALL(Mem_Alloc, sizeof(DirectSound));
        DirectSound_Object = sound != 0 ? CALL(DirectSound_Construct, sound) : 0;
        DirectSound_Owned = 1;
    }
    stream->pending = 0;
    stream->offset = 0;
    stream->unknown_18 = 0;
    stream->size = 0;
    return (uint32_t)stream;
}

/* sets the object's vtable pointer to StreamBuffer_BaseVtable */
GAME_FN(0x48fc00, THISCALL, void, StreamBuffer_ConstructBase, (StreamBuffer *self)) {
    self->vtbl = ADDR(StreamBuffer_BaseVtable);
}

/* scalar deleting destructor */
GAME_FN(0x48fc10, THISCALL, StreamBuffer *, StreamBuffer_DeleteBase, (StreamBuffer *self, uint32_t flags)) {
    self->vtbl = ADDR(StreamBuffer_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}

/* clears the four fields from 0x10 on */
GAME_FN(0x48fc30, THISCALL, uint32_t, StreamBuffer_ClearState, (StreamBuffer *self)) {
    self->pending = 0;
    self->offset = 0;
    self->unknown_18 = 0;
    self->size = 0;
    return 1;
}

/* returns the buffer's size in bytes */
GAME_FN(0x48fc50, THISCALL, uint32_t, StreamBuffer_GetSize, (StreamBuffer *self)) {
    return self->size;
}

/* Builds a DSBUFFERDESC and asks DirectSound to create a sound buffer. */
typedef struct SoundBufferDesc {
    uint32_t dwSize;         /* 0x00 */
    uint32_t dwFlags;        /* 0x04 */
    uint32_t dwBufferBytes;  /* 0x08 */
    uint32_t dwReserved;     /* 0x0c */
    uint32_t lpwfxFormat;    /* 0x10 */
} SoundBufferDesc;
_Static_assert(offsetof(SoundBufferDesc, dwSize) == 0x00 &&
               offsetof(SoundBufferDesc, dwFlags) == 0x04 &&
               offsetof(SoundBufferDesc, dwBufferBytes) == 0x08 &&
               offsetof(SoundBufferDesc, dwReserved) == 0x0c &&
               offsetof(SoundBufferDesc, lpwfxFormat) == 0x10, "SoundBufferDesc");

typedef struct SoundBufferCreator {
    uint32_t *vtbl;          /* 0x00 */
    void *dsWrapper;         /* 0x04 */
    uint32_t buffer;         /* 0x08 */
    void *formatSource;      /* 0x0c */
    uint8_t pad[0x0c];       /* 0x10 */
    uint32_t formatSize;     /* 0x1c */
    uint32_t sourceArg;      /* 0x20 */
} SoundBufferCreator;
_Static_assert(offsetof(SoundBufferCreator, vtbl) == 0x00 &&
               offsetof(SoundBufferCreator, dsWrapper) == 0x04 &&
               offsetof(SoundBufferCreator, buffer) == 0x08 &&
               offsetof(SoundBufferCreator, formatSource) == 0x0c &&
               offsetof(SoundBufferCreator, formatSize) == 0x1c &&
               offsetof(SoundBufferCreator, sourceArg) == 0x20, "SoundBufferCreator");

GAME_FN(0x48fc60, THISCALL, uint32_t, StreamBuffer_CreateBuffer, (SoundBufferCreator *self, uint32_t param))
{
    SoundBufferDesc desc;
    void *source;
    uint32_t *vtbl;
    uint32_t result;
    void *ds;
    void *dsWrapper;

    self->sourceArg = param;
    desc.dwSize = 0x14;
    desc.dwFlags = 0x18088;
    desc.dwBufferBytes = 0;
    desc.dwReserved = 0;
    desc.lpwfxFormat = 0;

    source = self->formatSource;
    vtbl = *(uint32_t **)source;
    result = CALL_THIS(vtbl[0x28 / 4], source, param);
    self->formatSize = result;
    desc.dwBufferBytes = result;

    source = self->formatSource;
    vtbl = *(uint32_t **)source;
    result = CALL_THIS(vtbl[0x20 / 4], source);
    desc.lpwfxFormat = result;

    dsWrapper = self->dsWrapper;
    ds = (void *)FIELD(uint32_t, dsWrapper, 0x04);
    vtbl = *(uint32_t **)ds;

    if ((int32_t)CALL_STD(vtbl[0x0c / 4], ds, &desc, &self->buffer, 0) < 0)
        return 0;

    CALL_THIS(self->vtbl[0x1c / 4], self);
    return self->buffer;
}

enum { DSBUFFER_LOCK = 0x2c, DSBUFFER_STOP = 0x48, DSBUFFER_UNLOCK = 0x4c, DSBUFFER_RESTORE = 0x50 };

#define DSERR_BUFFERLOST 0x88780096u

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

GAME_FN(0x48fec0, THISCALL, uint32_t, StreamBuffer_GetOffset, (StreamBuffer *self)) {
    return self->offset;
}

/* Clears the fill state, then forwards the argument to a virtual method of the reader. */
GAME_FN(0x48fed0, THISCALL, uint32_t, StreamBuffer_Rewind, (StreamBuffer *self, uint32_t arg)) {
    self->pending = 0;
    self->offset = 0;
    self->unknown_18 = 0;

    void *reader = (void *)self->reader;
    return VCALL(reader, 0x18, arg);
}

GAME_DELETE(0x48fef0, StreamBuffer_Delete, StreamBuffer_Destruct)

/* destructor: releases the DirectSound buffer, drops one DirectSound user and resets the vtable */
GAME_FN(0x48ff10, THISCALL, void, StreamBuffer_Destruct, (StreamBuffer *self)) {
    self->vtbl = ADDR(StreamBuffer_Vtable);
    if (self->buffer != 0) {
        uint32_t buffer = self->buffer;
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, buffer, 0), 0x48), buffer);
        buffer = self->buffer;
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, buffer, 0), 0x08), buffer);
        self->buffer = 0;
    }
    DirectSound_Users = DirectSound_Users - 1;
    if (DirectSound_Users == 0) {
        uint8_t owned = DirectSound_Owned;
        DirectSound_Owned = 0;
        if (owned != 0) {
            uint32_t object = DirectSound_Object;
            DirectSound_Object = 0;
            if (object != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, object, 0), 4), object, 1);
            }
        } else {
            DirectSound_Object = 0;
        }
    }
    self->vtbl = ADDR(StreamBuffer_BaseVtable);
}

GAME_EMPTY_INIT(0x48ffb0, StreamBuffer_StaticInit)
