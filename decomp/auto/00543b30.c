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
GAME_FN(0x543b30, THISCALL, uint32_t, Reader_Read_543b30, (Reader *self, void *dst, uint32_t len)) {
    if (self->buffer != 0) {
        uint32_t pos = CALL_THIS(self->vtable[5], self);
        if ((uint32_t)(pos + len) <= self->capacity) {
            return CALL_CDECL(0x5c59a3, dst, 1, len, self->buffer);
        } else {
            uint32_t src = self->buffer;
            uint32_t pos2 = CALL_THIS(self->vtable[5], self);
            uint32_t count = self->capacity - pos2;
            return CALL_CDECL(0x5c59a3, dst, 1, count, src);
        }
    }

    {
        uint32_t current = self->pos;
        if (current == 0) {
            return 2;
        }
        if (current >= (uint32_t)(self->field_0c + self->field_08)) {
            return 1;
        }

        volatile uint32_t *sw = (volatile uint32_t *)(void *)(uint32_t)current;
        volatile uint32_t *dw = (volatile uint32_t *)dst;
        uint32_t words = len >> 2;
        while (words != 0) {
            *dw = *sw;
            dw++;
            sw++;
            words--;
        }

        volatile uint8_t *sb = (volatile uint8_t *)sw;
        volatile uint8_t *db = (volatile uint8_t *)dw;
        uint32_t bytes = len & 3;
        while (bytes != 0) {
            *db = *sb;
            db++;
            sb++;
            bytes--;
        }

        *(volatile uint32_t *)&self->pos = *(volatile uint32_t *)&self->pos + len;
        return 0;
    }
}
