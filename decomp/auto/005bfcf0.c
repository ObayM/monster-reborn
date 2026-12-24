#include "../decomp.h"

typedef struct GameString GameString;
struct GameString {
    uint32_t unknown0; /* 0x00 */
    uint8_t *data;     /* 0x04 */
    uint32_t len;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
};
_Static_assert(offsetof(GameString, data) == 4 &&
               offsetof(GameString, len) == 8 &&
               offsetof(GameString, cap) == 0xc, "GameString");

static uint32_t scan_len_fwd(const uint8_t *p) {
    volatile const uint8_t *q = p;
    uint32_t n = 0;
    while (q[n] != 0) {
        n++;
    }
    return n;
}

/* forwards copy matching rep movsd followed by rep movsb */
static void copy_fwd_repmovs(uint8_t *dst, const uint8_t *src, uint32_t count) {
    volatile const uint8_t *s = src;
    volatile uint8_t *d = dst;
    uint32_t words = count >> 2;

    while (words != 0) {
        uint32_t v = (uint32_t)s[0]
                   | ((uint32_t)s[1] << 8)
                   | ((uint32_t)s[2] << 16)
                   | ((uint32_t)s[3] << 24);
        d[0] = (uint8_t)v;
        d[1] = (uint8_t)(v >> 8);
        d[2] = (uint8_t)(v >> 16);
        d[3] = (uint8_t)(v >> 24);
        s += 4;
        d += 4;
        words--;
    }

    uint32_t bytes = count & 3;
    while (bytes != 0) {
        *d = *s;
        s++;
        d++;
        bytes--;
    }
}

/* string replace: removes n chars at pos and inserts count bytes from src */
GAME_FN(0x5bfcf0, THISCALL, uint32_t, String_Replace_5bfcf0, (GameString *self, uint32_t pos, uint32_t n, const uint8_t *src, uint32_t count)) {
    if (self->len < pos) {
        CALL_CDECL(0x5c1d02);
    }

    uint32_t cur_len = self->len;
    uint32_t rem = cur_len - pos;
    uint32_t n_clamped = n;
    if (rem < n_clamped) {
        n_clamped = rem;
        *(uint32_t *)((uint8_t *)guest_frame() + 0x1c) = n_clamped;
    }

    uint32_t maxsize = GAME_VAR(uint32_t, 0x5da354);
    if (maxsize - count <= cur_len - n_clamped) {
        CALL_CDECL(0x5c1ad6);
    }

    uint8_t *saved_old = self->data;
    if (saved_old != NULL) {
        uint8_t h = saved_old[-1];
        if (h != 0 && h != 0xFF) {
            CALL_THIS(0x402850, self, 1);
            uint32_t old_len = scan_len_fwd(saved_old);
            if ((CALL_THIS(0x402980, self, old_len, 1) & 0xFF) != 0) {
                if (old_len != 0) {
                    copy_fwd_repmovs(self->data, saved_old, old_len);
                }
                uint8_t *nd = self->data;
                self->len = old_len;
                nd[old_len] = 0;
            }
        }
    }

    uint32_t tail = self->len - pos - n_clamped;
    if (count < n_clamped) {
        uint32_t base = (uint32_t)self->data + pos;
        CALL_CDECL(0x5c38c0, base + count, base + n_clamped, tail);
    }

    if (count == 0 && n_clamped == 0) {
        return (uint32_t)self;
    }

    uint32_t new_len = (count - n_clamped) + self->len;
    if (new_len > 0xFFFFFFFDu) {
        CALL_CDECL(0x5c1ad6);
    }

    uint8_t *d = self->data;
    if (d != NULL && d[-1] != 0 && d[-1] != 0xFF) {
        if (new_len == 0) {
            uint8_t old_h = d[-1];
            d[-1] = (uint8_t)(old_h - 1);
            CALL_THIS(0x402850, self, 0);
            return (uint32_t)self;
        }
        CALL_THIS(0x402aa0, self, new_len);
    } else {
        if (new_len == 0) {
            if (d == NULL) {
                return (uint32_t)self;
            }
            self->len = 0;
            *d = 0;
            return (uint32_t)self;
        }
        if (self->cap < new_len) {
            CALL_THIS(0x402aa0, self, new_len);
        }
    }

    if (n_clamped < count) {
        uint32_t base = (uint32_t)self->data + pos;
        CALL_CDECL(0x5c38c0, base + count, base + n_clamped, tail);
    }

    if (count != 0) {
        uint8_t *dst = (uint8_t *)((uint32_t)self->data + pos);
        copy_fwd_repmovs(dst, src, count);
    }

    uint8_t *final_data = self->data;
    self->len = new_len;
    final_data[new_len] = 0;

    return (uint32_t)self;
}
