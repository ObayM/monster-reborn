#include "../decomp.h"

static uint32_t rd32_44a3d0(uint32_t p, uint32_t off) {
    return *(uint32_t *)(uintptr_t)(p + off);
}
static uint8_t rd8_44a3d0(uint32_t p, uint32_t off) {
    return *(uint8_t *)(uintptr_t)(p + off);
}
static void wr32_44a3d0(uint32_t p, uint32_t off, uint32_t v) {
    *(uint32_t *)(uintptr_t)(p + off) = v;
}
static void wr8_44a3d0(uint32_t p, uint32_t off, uint8_t v) {
    *(uint8_t *)(uintptr_t)(p + off) = v;
}

/* transfers 8-byte blocks between a record list and the stream object, clearing the list on one path */
GAME_FN(0x44a3d0, CDECLCALL, uint32_t, Stream_XferReplayEvents, (uint32_t self, uint32_t list))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t self_v = self;
    uint32_t list_v = list;

    if (rd8_44a3d0(self_v, 0x14) != 0) {
        uint32_t begin;
        uint32_t cnt;

        begin = rd32_44a3d0(list_v, 0x04);
        if (begin == 0) {
            cnt = 0;
        } else {
            cnt = (uint32_t)((int32_t)(rd32_44a3d0(list_v, 0x08) - begin) >> 4);
        }
        *(uint32_t *)(frame + 0x2c) = cnt;
        CALL(ByteBuffer_TransferInt, self_v, (uint32_t)(uintptr_t)(frame + 0x2c));

        {
            uint32_t cur = rd32_44a3d0(list_v, 0x04);
            uint32_t end = rd32_44a3d0(list_v, 0x08);

            *(uint32_t *)(frame + 0x10) = cur;
            if (cur != end) {
                do {
                    uint32_t data = rd32_44a3d0(cur, 0x04);

                    if (rd8_44a3d0(self_v, 0x14) != 0) {
                        uint32_t i;
                        for (i = 0; i < 8; i++) {
                            uint32_t ctx = rd32_44a3d0(self_v, 0x0c);
                            CALL(Vector_InsertByte, self_v + 4, ctx, data + i);
                        }
                    } else {
                        uint32_t n = 0;
                        do {
                            uint32_t idx = rd32_44a3d0(self_v, 0x18);
                            uint32_t src;
                            n++;
                            wr32_44a3d0(self_v, 0x18, idx + 1);
                            src = rd32_44a3d0(self_v, 0x08);
                            wr8_44a3d0(data, n - 1, rd8_44a3d0(src, idx));
                        } while ((int32_t)n < 8);
                    }

                    end = rd32_44a3d0(list_v, 0x08);
                    cur += 0x10;
                    *(uint32_t *)(frame + 0x10) = cur;
                } while (cur != end);
            }
        }
        return self_v;
    } else {
        uint32_t begin;
        uint32_t end;
        int32_t k;

        CALL(ByteBuffer_TransferInt, self_v, (uint32_t)(uintptr_t)(frame + 0x10));

        begin = rd32_44a3d0(list_v, 0x04);
        end = rd32_44a3d0(list_v, 0x08);
        CALL(Vector_DestroyRefs, begin, end);
        wr32_44a3d0(list_v, 0x08, begin);

        if ((int32_t)*(uint32_t *)(frame + 0x10) <= 0) {
            return self_v;
        }

        k = 0;
        do {
            if (rd8_44a3d0(self_v, 0x14) != 0) {
                uint32_t i;
                for (i = 0; i < 8; i++) {
                    uint32_t ctx = rd32_44a3d0(self_v, 0x0c);
                    CALL(Vector_InsertByte, self_v + 4, ctx,
                              (uint32_t)(uintptr_t)(frame + 0x14 + i));
                }
            } else {
                uint32_t n = 0;
                do {
                    uint32_t idx = rd32_44a3d0(self_v, 0x18);
                    uint32_t src;
                    n++;
                    wr32_44a3d0(self_v, 0x18, idx + 1);
                    src = rd32_44a3d0(self_v, 0x08);
                    frame[0x14 + (n - 1)] = rd8_44a3d0(src, idx);
                } while ((int32_t)n < 8);
            }

            CALL(Replay_AddEvent, (uint32_t)(uintptr_t)(frame + 0x14));
            k++;
        } while (k < (int32_t)*(uint32_t *)(frame + 0x10));
        return self_v;
    }
}
