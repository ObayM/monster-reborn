/* Reading and writing save data bytes */
#include "../types/game_file.h"

/* resets a buffer's end pointer to its start (vector clear-style), returns the old end pointer */
GAME_FN(0x55d890, THISCALL, uint32_t, ByteBuffer_BeginWrite, (uint8_t *self)) {
    uint32_t old_end = FIELD(uint32_t, self, 0x0c);
    FIELD(uint32_t, self, 0x0c) = FIELD(uint32_t, self, 0x08);
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint8_t, self, 0x14) = 1;
    return old_end;
}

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

/* Writes or reads four bytes, by the buffer's mode. */
GAME_FN(0x55d910, THISCALL, uint32_t, ByteBuffer_TransferInt, (uint8_t *self, uint8_t *out)) {
    if (FIELD(uint8_t, self, 0x14) != 0) {
        for (int32_t i = 0; i < 4; i++) {
            uint8_t *pos = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x0c);
            CALL(Vector_InsertBytes, self + 4, pos, 1, out + i);
        }
        return (uint32_t)(uintptr_t)self;
    }

    for (int32_t i = 0; i < 4; i++) {
        uint32_t index = *(volatile uint32_t *)(self + 0x18);
        *(volatile uint32_t *)(self + 0x18) = index + 1;
        uint32_t buf = *(volatile uint32_t *)(self + 8);
        out[i] = *(volatile uint8_t *)(uintptr_t)(buf + index);
    }
    return (uint32_t)(uintptr_t)self;
}

/* saves the buffer's vector into the file named by the string argument, then releases that string's text */
GAME_FN(0x55d970, THISCALL, uint32_t, ByteBuffer_SaveFile,
        (uint8_t *self, uint32_t path_alloc, uint32_t path_text, uint32_t path_length, uint32_t path_room))
{
    GameFile file;
    uint32_t result;
    uint32_t release_ptr;

    CALL(GameFile_Construct, (uint32_t)&file);

    result = CALL(GameFile_SaveVector, (uint32_t)&file,
                  (uint32_t)STACK_ARGS(uint32_t, 0),
                  self + 4);

    CALL(GameFile_Destruct, &file);

    /* the string argument goes out of scope here: its text is dropped unless someone else still uses it */
    release_ptr = ((volatile uint32_t *)STACK_ARGS(uint32_t, 0))[1];
    if (release_ptr != 0) {
        uint8_t refcount = *(volatile uint8_t *)(release_ptr - 1);

        if (refcount != 0 && refcount != 0xff) {
            *(volatile uint8_t *)(release_ptr - 1) = (uint8_t)(refcount - 1);
            return result;
        }
        CALL(Mem_Free, release_ptr - 1);
    }

    return result;
}

/* calls GameFile_LoadIntoVector on a temp object with (&arg1, this+4), destroys the temp, then releases the refcounted string arg2 */
GAME_FN(0x55da10, THISCALL, uint32_t, ByteBuffer_LoadFile, (uint32_t self, uint32_t arg1, uint8_t *arg2, uint32_t arg3, uint32_t arg4)) {
    uint32_t tmp[12];
    uint32_t r;
    uint8_t c;
    CALL(GameFile_Construct, (uint32_t)tmp);
    r = CALL(GameFile_LoadIntoVector, (uint32_t)tmp, (uint32_t)STACK_ARGS(uint32_t, 0), self + 4);
    CALL(GameFile_Destruct, (uint32_t)tmp);
    if (arg2 != 0) {
        c = arg2[-1];
        if (c != 0 && c != 0xff) {
            arg2[-1] = (uint8_t)(c - 1);
            return r;
        }
        CALL(Mem_Free, (uint32_t)(arg2 - 1));
    }
    return r;
}

GAME_EMPTY_INIT(0x55dab0, ByteBuffer_StaticInit1)
GAME_EMPTY_INIT(0x55dae0, ByteBuffer_StaticInit2)
