#include "../types/std.h"

/* the part of the byte buffer this function uses: a vector of bytes plus a write-to-vector flag and a read position */
typedef struct ByteBuffer {
    uint8_t head[4];     /* 0x00 */
    Vector bytes;        /* 0x04 */
    uint8_t to_vector;   /* 0x14  when set, new bytes go into the vector instead of the stream */
    uint8_t pad[3];
    uint32_t read_pos;   /* 0x18 */
} ByteBuffer;

/* copies the next byte of a stream/buffer to *out, or inserts into a vector once the flag at 0x14 is set */
GAME_FN(0x55d8d0, THISCALL, uint32_t, ByteBuffer_TransferByte, (uint8_t *self, uint8_t *out)) {
    ByteBuffer *buf = (ByteBuffer *)self;
    if (buf->to_vector != 0) {
        CALL(Vector_InsertBytes, &buf->bytes, buf->bytes.last, 1, out);
        return (uint32_t)(uintptr_t)self;
    }
    uint32_t pos = buf->read_pos;
    uint8_t *data = buf->bytes.first;
    *out = data[pos];
    buf->read_pos = pos + 1;
    return (uint32_t)(uintptr_t)self;
}
