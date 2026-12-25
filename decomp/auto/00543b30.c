#include "../decomp.h"

typedef struct Reader Reader;
struct Reader {
    uint32_t *vtable;   /* 0x00 */
    uint32_t buffer;    /* 0x04 */
    uint32_t field_08;  /* 0x08 */
    uint32_t field_0c;  /* 0x0c */
    uint32_t pos;       /* 0x10 */
    uint32_t pad_14[5]; /* 0x14 */
    uint32_t capacity;  /* 0x28 */
};
_Static_assert(offsetof(Reader, vtable) == 0x00 &&
               offsetof(Reader, buffer) == 0x04 &&
               offsetof(Reader, field_08) == 0x08 &&
               offsetof(Reader, field_0c) == 0x0c &&
               offsetof(Reader, pos) == 0x10 &&
               offsetof(Reader, capacity) == 0x28, "Reader");

/* Reads len bytes from this reader into dst, with stream-buffer fallback. */
GAME_FN(0x543b30, THISCALL, uint32_t, GameFile_Read, (Reader *self, void *dst, uint32_t len)) {
    if (self->buffer != 0) {
        uint32_t file_pos = CALL_THIS(self->vtable[5], self);
        if ((uint32_t)(file_pos + len) <= self->capacity) {
            return CALL(Crt_FRead, dst, 1, len, self->buffer);
        } else {
            uint32_t file = self->buffer;
            uint32_t file_pos2 = CALL_THIS(self->vtable[5], self);
            uint32_t remaining = self->capacity - file_pos2;
            return CALL(Crt_FRead, dst, 1, remaining, file);
        }
    }

    {
        uint32_t memory_pos = self->pos;
        if (memory_pos == 0) {
            return 2;
        }
        if (memory_pos >= (uint32_t)(self->field_0c + self->field_08)) {
            return 1;
        }

        volatile uint32_t *src_word = (volatile uint32_t *)(void *)(uint32_t)memory_pos;
        volatile uint32_t *dst_word = (volatile uint32_t *)dst;
        uint32_t words = len >> 2;
        while (words != 0) {
            *dst_word = *src_word;
            dst_word++;
            src_word++;
            words--;
        }

        volatile uint8_t *src_byte = (volatile uint8_t *)src_word;
        volatile uint8_t *dst_byte = (volatile uint8_t *)dst_word;
        uint32_t bytes = len & 3;
        while (bytes != 0) {
            *dst_byte = *src_byte;
            dst_byte++;
            src_byte++;
            bytes--;
        }

        *(volatile uint32_t *)&self->pos = *(volatile uint32_t *)&self->pos + len;
        return 0;
    }
}
