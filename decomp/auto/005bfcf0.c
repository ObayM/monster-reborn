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

static uint32_t rep_strlen(const uint8_t *p) {
    uint32_t n = 0;
    while (p[n] != 0) n++;
    return n;
}

/* matches rep movsd followed by rep movsb with DF clear */
static void rep_copy_fwd(uint8_t *dst, const uint8_t *src, uint32_t count) {
    uint32_t words = count >> 2;
    while (words != 0) {
        uint32_t v = (uint32_t)src[0]
                   | ((uint32_t)src[1] << 8)
                   | ((uint32_t)src[2] << 16)
                   | ((uint32_t)src[3] << 24);
        dst[0] = (uint8_t)v;
        dst[1] = (uint8_t)(v >> 8);
        dst[2] = (uint8_t)(v >> 16);
        dst[3] = (uint8_t)(v >> 24);
        src += 4;
        dst += 4;
        words--;
    }
    uint32_t bytes = count & 3;
    while (bytes != 0) {
        *dst = *src;
        dst++;
        src++;
        bytes--;
    }
}

/* string replace: removes n chars at pos and inserts count bytes from src */
GAME_FN(0x5bfcf0, THISCALL, uint32_t, String_Replace_5bfcf0, (GameString *self, uint32_t pos, uint32_t n, const uint8_t *src, uint32_t count)) {
    if (self->len < pos) {
        CALL_CDECL(0x5c1d02);
    }

    uint32_t rem = self->len - pos;
    uint32_t n_clamped = n;
    if (rem < n_clamped) {
        n_clamped = rem;
    }

    uint32_t maxsize = GAME_VAR(uint32_t, 0x5da354);
    if (maxsize - count <= self->len - n_clamped) {
        CALL_CDECL(0x5c1ad6);
    }

    uint8_t *saved_old = self->data;
    if (saved_old != NULL) {
        uint8_t h = saved_old[-1];
        if (h != 0 && h != 0xFF) {
            CALL_THIS(0x402850, self, 1);
            uint32_t old_len = rep_strlen(saved_old);
            if ((CALL_THIS(0x402980, self, old_len, 1) & 0xFF) != 0) {
                rep_copy_fwd(self->data, saved_old, old_len);
                uint8_t *nd = self->data;
                self->len = old_len;
                nd[old_len] = 0;
            }
        }
    }

    uint32_t len2 = self->len;
    uint32_t tail = len2 - pos - n_clamped;

    if (count < n_clamped) {
        uint32_t base = (uint32_t)self->data + pos;
        CALL_CDECL(0x5c38c0, base + n_clamped == 0 ? 0 : (uint32_t)self->data + pos + count,
                   base + n_clamped, tail);
    }

    if (count == 0 && n_clamped == 0) {
        return (uint32_t)self;
    }

    uint32_t len3 = self->len;
    uint32_t new_len = (count - n_clamped) + len3;
    if (new_len > 0xFFFFFFFDu) {
        CALL_CDECL(0x5c1ad6);
    }

    uint8_t *d = self->data;
    if (d != NULL && d[-1] != 0 && d[-1] != 0xFF) {
        if (new_len == 0) {
            uint8_t h = d[-1];
            d[-1] = (uint8_t)(h - 1);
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

    uint8_t *dst = (uint8_t *)((uint32_t)self->data + pos);
    rep_copy_fwd(dst, src, count);
    uint8_t *final_data = self->data;
    self->len = new_len;
    final_data[new_len] = 0;

    return (uint32_t)self;
}
