#include "../decomp.h"

/* grows a wide-char string: allocates a buffer with room for at least size units, copies the old text over and releases the old buffer */
typedef struct WideStr54d270 WideStr54d270;
struct WideStr54d270 {
    uint32_t reserved; /* 0x00 */
    uint16_t *data;    /* 0x04 */
    uint32_t len;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
};
_Static_assert(offsetof(WideStr54d270, data) == 4 && offsetof(WideStr54d270, len) == 8 &&
               offsetof(WideStr54d270, cap) == 0xc, "WideStr54d270");

GAME_FN(0x54d270, THISCALL, uint32_t, WideString_Grow, (WideStr54d270 *self, uint32_t size)) {
    uint32_t room = size | 0x1f;
    if (room > 0x7ffffffdu) {
        room = size;
    }
    uint32_t units = room + 2;
    if ((int32_t)units < 0) {
        units = 0;
    }
    uint32_t raw = CALL(Mem_Alloc, units * 2);

    uint32_t oldlen = self->len;
    uint32_t kept = oldlen;
    if (kept != 0) {
        if (kept > room) {
            kept = room;
        }
        uint32_t dst = raw + 2;
        uint16_t *src = self->data;
        if (kept != 0) {
            do {
                *(uint16_t *)(uintptr_t)dst = *src++;
                dst += 2;
                kept--;
            } while (kept != 0);
        }
    }

    /* the old text's users byte sits one before data, the allocation itself one before that */
    uint32_t old_text = (uint32_t)(uintptr_t)self->data;
    if (old_text != 0) {
        uint8_t users = *(uint8_t *)(uintptr_t)(old_text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, old_text - 2);
        } else {
            *(uint8_t *)(uintptr_t)(old_text - 1) = (uint8_t)(users - 1);
        }
    }

    self->len = 0;
    uint32_t new_text = raw + 2;
    self->data = (uint16_t *)(uintptr_t)new_text;
    *(uint8_t *)(uintptr_t)(new_text - 1) = 0;
    self->cap = room;

    uint32_t newlen = oldlen > room ? room : oldlen;
    self->len = newlen;
    self->data[newlen] = 0;
    return new_text;
}
