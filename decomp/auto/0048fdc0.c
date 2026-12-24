#include "../decomp.h"

/* Locks a DirectSound buffer around a processor callback, handling buffer-lost restore and wrap-around. */
typedef struct StreamState_48fdc0 {
    uint32_t field00;       /* 0x00 */
    void *checkObj;         /* 0x04 */
    void *dsb;              /* 0x08 */
    void *processor;        /* 0x0c */
    uint32_t pending;       /* 0x10 */
    uint32_t offset;        /* 0x14 */
    uint32_t field18;       /* 0x18 */
    uint32_t capacity;      /* 0x1c */
} StreamState_48fdc0;
_Static_assert(offsetof(StreamState_48fdc0, checkObj) == 0x04 &&
               offsetof(StreamState_48fdc0, dsb) == 0x08 &&
               offsetof(StreamState_48fdc0, processor) == 0x0c &&
               offsetof(StreamState_48fdc0, pending) == 0x10 &&
               offsetof(StreamState_48fdc0, offset) == 0x14 &&
               offsetof(StreamState_48fdc0, capacity) == 0x1c, "StreamState_48fdc0");

static uint32_t Stream_VtblSlot_48fdc0(void *obj, uint32_t byteOffset) {
    uint32_t vtbl = *(uint32_t *)obj;
    return *(uint32_t *)(vtbl + byteOffset);
}

GAME_FN(0x48fdc0, THISCALL, uint32_t, Stream_Process_48fdc0, (StreamState_48fdc0 *self, uint32_t arg)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *dataOutSlot = (uint32_t *)(frame + 0x0c);
    uint32_t *bytesOutSlot = (uint32_t *)(frame + 0x14);

    *dataOutSlot = (uint32_t)self;

    uint32_t edi = *bytesOutSlot;
    uint32_t off = self->offset;
    uint32_t eax = self->pending;
    edi += eax;
    eax = self->capacity;
    self->pending = 0;
    uint32_t end = off + edi;
    if (end > eax) {
        eax -= off;
        edi -= eax;
        self->pending = edi;
        edi = eax;
    }

    void *dsb = self->dsb;
    uint32_t fn = Stream_VtblSlot_48fdc0(dsb, 0x2c);
    uint32_t hr = CALL_STD(fn, dsb, off, edi,
                           (uint32_t)dataOutSlot, (uint32_t)bytesOutSlot, 0, 0, 0);

    if (hr == 0x88780096u) {
        CALL_THIS(0x4a6cb0, self->checkObj);

        dsb = self->dsb;
        fn = Stream_VtblSlot_48fdc0(dsb, 0x50);
        CALL_STD(fn, dsb);

        dsb = self->dsb;
        off = self->offset;
        fn = Stream_VtblSlot_48fdc0(dsb, 0x2c);
        hr = CALL_STD(fn, dsb, off, edi,
                      (uint32_t)dataOutSlot, (uint32_t)bytesOutSlot, 0, 0, 0);
    }

    if ((int32_t)hr < 0) {
        dsb = self->dsb;
        fn = Stream_VtblSlot_48fdc0(dsb, 0x48);
        CALL_STD(fn, dsb);
        return 8;
    }

    uint32_t data = *dataOutSlot;
    uint32_t bytes = *bytesOutSlot;
    void *processor = self->processor;
    fn = Stream_VtblSlot_48fdc0(processor, 0x0c);
    uint32_t processed = CALL_THIS(fn, processor, data, bytes);

    uint32_t unlockData = *dataOutSlot;
    uint32_t unlockBytes = *bytesOutSlot;
    dsb = self->dsb;
    fn = Stream_VtblSlot_48fdc0(dsb, 0x4c);
    hr = CALL_STD(fn, dsb, unlockData, unlockBytes, 0, 0);

    if ((int32_t)hr < 0) {
        return 10;
    }

    uint32_t sum = processed + self->offset;
    uint32_t remainder = sum % self->capacity;
    self->offset = remainder;
    if (processed < edi) {
        self->pending = edi - processed;
    }
    return processed;
}
