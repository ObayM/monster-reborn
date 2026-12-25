#include "../types/std.h"

typedef struct StreamBuf {
    uint8_t pad[4];
    Vector bytes;           /* 0x04  the buffered bytes, appended when writing */
    uint8_t writing;        /* 0x14  non-zero while the stream records instead of plays back */
    uint32_t read_pos;      /* 0x18  next byte to hand out when reading */
} StreamBuf;
_Static_assert(sizeof(StreamBuf) == 0x1c, "StreamBuf");

/* writes the replay event list into the stream, or reads it back and replays the events */
GAME_FN(0x44a3d0, CDECLCALL, uint32_t, Stream_XferReplayEvents, (StreamBuf *self, Vector *list))
{
    uint8_t *frame = (uint8_t *)guest_frame();

    if (self->writing) {
        uint8_t *first = list->first;
        uint32_t count = 0;

        if (first)
            count = (uint32_t)((int32_t)(list->last - first) >> 4);
        FIELD(uint32_t, frame, 0x2c) = count;
        CALL(ByteBuffer_TransferInt, self, frame + 0x2c);

        SharedRef *cur = (SharedRef *)list->first;
        SharedRef *end = (SharedRef *)list->last;
        FIELD(uint32_t, frame, 0x10) = (uint32_t)(uintptr_t)cur;
        while (cur != end) {
            uint8_t *data = cur->obj;

            if (self->writing) {
                for (uint32_t i = 0; i < 8; i++)
                    CALL(Vector_InsertByte, &self->bytes, self->bytes.last, data + i);
            } else {
                for (uint32_t i = 0; (int32_t)i < 8; i++) {
                    uint32_t index = self->read_pos;
                    self->read_pos = index + 1;
                    uint8_t *src = self->bytes.first;
                    data[i] = src[index];
                }
            }

            end = (SharedRef *)list->last;
            cur++;
            FIELD(uint32_t, frame, 0x10) = (uint32_t)(uintptr_t)cur;
        }
    } else {
        CALL(ByteBuffer_TransferInt, self, frame + 0x10);

        uint8_t *first = list->first;
        uint8_t *last = list->last;
        CALL(Vector_DestroyRefs, first, last);
        list->last = first;

        for (int32_t k = 0; k < (int32_t)FIELD(uint32_t, frame, 0x10); k++) {
            if (self->writing) {
                for (uint32_t i = 0; i < 8; i++)
                    CALL(Vector_InsertByte, &self->bytes, self->bytes.last, frame + 0x14 + i);
            } else {
                for (uint32_t i = 0; (int32_t)i < 8; i++) {
                    uint32_t index = self->read_pos;
                    self->read_pos = index + 1;
                    uint8_t *src = self->bytes.first;
                    frame[0x14 + i] = src[index];
                }
            }

            CALL(Replay_AddEvent, (uint32_t *)(frame + 0x14));
        }
    }
    return (uint32_t)(uintptr_t)self;
}
