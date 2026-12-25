#include "../types/std.h"

/* writes the replay event list into the stream, or reads it back and replays the events */
GAME_FN(0x44a3d0, CDECLCALL, uint32_t, Stream_XferReplayEvents, (uint8_t *self, Vector *list))
{
    uint8_t *frame = (uint8_t *)guest_frame();

    if (FIELD(uint8_t, self, 0x14) != 0) {
        uint8_t *first = list->first;
        uint32_t count = 0;

        if (first)
            count = (uint32_t)((int32_t)(list->last - first) >> 4);
        FIELD(uint32_t, frame, 0x2c) = count;
        CALL(ByteBuffer_TransferInt, self, frame + 0x2c);

        uint8_t *cur = list->first;
        uint8_t *end = list->last;
        FIELD(uint32_t, frame, 0x10) = (uint32_t)(uintptr_t)cur;
        while (cur != end) {
            uint8_t *data = FIELD(uint8_t *, cur, 4);

            if (FIELD(uint8_t, self, 0x14) != 0) {
                for (uint32_t i = 0; i < 8; i++) {
                    uint8_t *pos = FIELD(uint8_t *, self, 0x0c);
                    CALL(Vector_InsertByte, self + 4, pos, data + i);
                }
            } else {
                for (uint32_t i = 0; (int32_t)i < 8; i++) {
                    uint32_t index = FIELD(uint32_t, self, 0x18);
                    FIELD(uint32_t, self, 0x18) = index + 1;
                    uint8_t *src = FIELD(uint8_t *, self, 0x08);
                    data[i] = src[index];
                }
            }

            end = list->last;
            cur += 0x10;
            FIELD(uint32_t, frame, 0x10) = (uint32_t)(uintptr_t)cur;
        }
    } else {
        CALL(ByteBuffer_TransferInt, self, frame + 0x10);

        uint8_t *first = list->first;
        uint8_t *last = list->last;
        CALL(Vector_DestroyRefs, first, last);
        list->last = first;

        for (int32_t k = 0; k < (int32_t)FIELD(uint32_t, frame, 0x10); k++) {
            if (FIELD(uint8_t, self, 0x14) != 0) {
                for (uint32_t i = 0; i < 8; i++) {
                    uint8_t *pos = FIELD(uint8_t *, self, 0x0c);
                    CALL(Vector_InsertByte, self + 4, pos, frame + 0x14 + i);
                }
            } else {
                for (uint32_t i = 0; (int32_t)i < 8; i++) {
                    uint32_t index = FIELD(uint32_t, self, 0x18);
                    FIELD(uint32_t, self, 0x18) = index + 1;
                    uint8_t *src = FIELD(uint8_t *, self, 0x08);
                    frame[0x14 + i] = src[index];
                }
            }

            CALL(Replay_AddEvent, frame + 0x14);
        }
    }
    return (uint32_t)(uintptr_t)self;
}
