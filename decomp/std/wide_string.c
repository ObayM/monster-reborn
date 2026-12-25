/* Shared wide strings */
#include "../decomp.h"

/* 16-bit element memmove with overlap handling */
GAME_FN(0x54c510, CDECLCALL, uint32_t, WideString_MoveChars, (uint32_t dst, uint32_t src, uint32_t count)) {
    uint32_t remaining = count;
    uint32_t out;
    uint32_t in;

    if (src < dst) {
        uint32_t src_end = src + remaining * 2u;
        if (dst < src_end) {
            /* the ranges overlap: copy backwards from the end */
            out = dst + remaining * 2u;
            in = src_end;
            if (remaining != 0u) {
                do {
                    uint16_t value = *(uint16_t *)(in - 2u);
                    in -= 2u;
                    out -= 2u;
                    remaining -= 1u;
                    *(uint16_t *)out = value;
                } while (remaining != 0u);
            }
            return dst;
        }
    }

    out = dst;
    in = src;
    if (remaining != 0u) {
        do {
            uint16_t value = *(uint16_t *)in;
            in += 2u;
            *(uint16_t *)out = value;
            out += 2u;
            remaining -= 1u;
        } while (remaining != 0u);
    }
    return dst;
}

/* a wide string, laid out like String but with a two-byte header: the byte in front counts who
 * else uses it, and the allocation starts one byte earlier still */
typedef struct WideString WideString;

struct WideString {
    uint8_t alloc;          /* 0x00 */
    uint16_t *text;         /* 0x04 */
    uint32_t length;        /* 0x08 */
    uint32_t room;          /* 0x0c */
};
_Static_assert(sizeof(WideString) == 0x10, "WideString");

GAME_FN(0x54cf20, THISCALL, void, WideString_Free, (WideString *self)) {
    uint8_t *buf = (uint8_t *)self->text;
    if (buf != NULL) {
        uint8_t users = buf[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, buf - 2);
        } else {
            buf[-1] = (uint8_t)(users - 1);
        }
    }
    self->text = NULL;
    self->length = 0;
    self->room = 0;
}

/* shared wide string buffer: releases or detaches the old text, or makes room for size characters */
typedef struct WideStr54d270 {
    uint32_t reserved; /* 0x00 */
    uint32_t text;     /* 0x04  wide text, users byte at text-1 */
    uint32_t length;   /* 0x08 */
    uint32_t capacity; /* 0x0c */
} WideStr54d270;

/* the wide cousin of Text_Release and String_Free: counts the users byte in front of the text
 * down, or frees the block, which starts one wide char before the text; empties the string and
 * returns the address the caller passes on */
static uint32_t WideText_Free(WideStr54d270 *self)
{
    uint32_t text = self->text;
    uint32_t report = text;
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff)
            report = CALL(Mem_Free, text - 2);
        else
            *(uint8_t *)(text - 1) = users - 1;
    }
    self->text = 0;
    self->length = 0;
    self->capacity = 0;
    return report & 0xffffff00;
}

GAME_FN(0x54cf60, THISCALL, uint32_t, WideString_Reserve,
        (WideStr54d270 *self, uint32_t size, uint32_t flag))
{
    uint8_t discard = (uint8_t)flag;

    if (size > 0x7ffffffd)
        CALL(String_ThrowLengthError);

    uint32_t data = self->text;

    /* the text is still shared with other strings: size 0 only lets go of it,
     * otherwise Grow takes it over */
    if (data != 0) {
        uint8_t users = *(uint8_t *)(data - 1);
        if (users != 0 && users != 0xff) {
            if (size == 0)
                return WideText_Free(self);
            return (CALL(WideString_Grow, self, size) & 0xffffff00) | 1;
        }
    }

    if (size == 0) {
        if (discard == 0) {
            if (data != 0) {
                self->length = 0;
                *(uint16_t *)data = 0;
            }
            return data & 0xffffff00;
        }
        return WideText_Free(self);
    }

    if (discard != 0) {
        uint32_t capacity = self->capacity;
        if (capacity <= 0x1f && capacity >= size)
            return (data & 0xffffff00) | 1;
        WideText_Free(self);
        return (CALL(WideString_Grow, self, size) & 0xffffff00) | 1;
    }

    if (self->capacity >= size)
        return (data & 0xffffff00) | 1;
    return (CALL(WideString_Grow, self, size) & 0xffffff00) | 1;
}

/* the string object's copy-on-write buffer is detached into a freshly owned copy of itself */
typedef struct WideStr WideStr;

struct WideStr {
    uint32_t field0;    /* 0x00 */
    uint16_t *buf;      /* 0x04  refcounted wide buffer; refcount byte at (uint8_t*)buf - 1 */
    uint32_t len;       /* 0x08  length in 16-bit units */
    uint32_t cap;       /* 0x0c  capacity in 16-bit units */
};
_Static_assert(offsetof(WideStr, buf) == 4 && offsetof(WideStr, len) == 8 && offsetof(WideStr, cap) == 0xc, "WideStr");

GAME_FN(0x54d090, THISCALL, void, WideString_Unshare, (WideStr *self)) {
    uint16_t *src = self->buf;
    uint32_t length;
    uint16_t *cur;
    uint8_t ref;

    if (src == NULL) return;
    ref = ((uint8_t *)src)[-1];
    if (ref == 0 || ref == 0xff) return;

    ((uint8_t *)src)[-1] = (uint8_t)(ref - 1);
    self->buf = NULL;
    self->len = 0;
    self->cap = 0;

    length = CALL(WideStr_Len, (uint32_t)(uintptr_t)src);
    if (length > 0x7ffffffdu) {
        CALL(String_ThrowLengthError);
    }

    /* self->buf is read again here, after the calls above may have changed it */
    cur = self->buf;
    if (cur != NULL) {
        uint8_t cur_ref = ((uint8_t *)cur)[-1];
        if (cur_ref != 0 && cur_ref != 0xff) {
            if (length != 0) {
                CALL(WideString_Grow, self, length);
                goto copy;
            }
            ((uint8_t *)cur)[-1] = (uint8_t)(cur_ref - 1);
            CALL(WideString_Tidy, self, 0);
            return;
        }
    }
    if (length == 0) {
        CALL(WideString_Tidy, self, 1);
        return;
    }
    if (self->cap > 0x1fu || self->cap < length) {
        CALL(WideString_Tidy, self, 1);
        CALL(WideString_Grow, self, length);
    }
copy:
    {
        uint16_t *dst = self->buf;
        uint16_t *from = src;
        uint32_t left = length;
        while (left != 0) {
            *dst++ = *from++;
            left--;
        }
        dst = self->buf;
        self->len = length;
        dst[length] = 0;
    }
}

/* lets go of the wide string's buffer if asked to, then empties the string. The buffer starts one byte before the text */
typedef struct WideHolder54d170 WideHolder54d170;

struct WideHolder54d170 {
    uint32_t field0;  /* 0x00 */
    void *text;       /* 0x04 */
    uint32_t field8;  /* 0x08 */
    uint32_t fieldc;  /* 0x0c */
};
_Static_assert(offsetof(WideHolder54d170, text) == 4 && offsetof(WideHolder54d170, field8) == 8 &&
               offsetof(WideHolder54d170, fieldc) == 0xc, "WideHolder54d170");

GAME_FN(0x54d170, THISCALL, void, WideString_Tidy, (WideHolder54d170 *self, uint8_t release)) {
    if (release != 0 && self->text != NULL) {
        uint8_t *text = (uint8_t *)self->text;
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 2);
        else
            text[-1] = users - 1;
    }
    self->text = NULL;
    self->field8 = 0;
    self->fieldc = 0;
}

/* assigns a counted UTF-16 string from a source buffer, replacing the buffer when it is shared */
typedef struct WideStr54d1c0 WideStr54d1c0;

struct WideStr54d1c0 {
    uint8_t alloc;      /* 0x00 */
    uint16_t *text;     /* 0x04  the byte in front of the text counts who else uses the buffer */
    uint32_t length;    /* 0x08 */
    uint32_t room;      /* 0x0c */
};
_Static_assert(offsetof(WideStr54d1c0, text) == 4 && offsetof(WideStr54d1c0, length) == 8 &&
               offsetof(WideStr54d1c0, room) == 0xc, "WideStr54d1c0");

GAME_FN(0x54d1c0, THISCALL, uint32_t, WideString_Assign, (WideStr54d1c0 *self, const uint16_t *src, uint32_t len)) {
    if (len > 0x7ffffffd) {
        CALL(String_ThrowLengthError);
    }
    if (self->text != NULL) {
        uint8_t users = ((uint8_t *)self->text)[-1];
        if (users != 0 && users != 0xff) {
            /* the buffer is shared with another string, so it has to be replaced */
            if (len == 0) {
                ((uint8_t *)self->text)[-1] = (uint8_t)(users - 1);
                self->text = NULL;
                self->length = 0;
                self->room = 0;
                return (uint32_t)self;
            }
            CALL(WideString_Grow, self, len);
            goto Copy;
        }
    }
    if (len == 0) {
        CALL(WideString_Tidy, self, 1);
        return (uint32_t)self;
    }
    if (!(self->room <= 0x1f && self->room >= len)) {
        CALL(WideString_Tidy, self, 1);
        CALL(WideString_Grow, self, len);
    }
Copy:
    {
        uint16_t *dst = self->text;
        uint32_t n = len;
        while (n != 0) {
            *dst = *src;
            src++;
            dst++;
            n--;
        }
        self->length = len;
        self->text[len] = 0;
    }
    return (uint32_t)self;
}

/* grows a wide-char string: allocates a buffer with room for at least size units, copies the old text over and releases the old buffer */
typedef struct Grow_WideStr54d270 Grow_WideStr54d270;

struct Grow_WideStr54d270 {
    uint32_t reserved; /* 0x00 */
    uint16_t *data;    /* 0x04 */
    uint32_t len;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
};
_Static_assert(offsetof(Grow_WideStr54d270, data) == 4 && offsetof(Grow_WideStr54d270, len) == 8 &&
               offsetof(Grow_WideStr54d270, cap) == 0xc, "WideStr54d270");

GAME_FN(0x54d270, THISCALL, uint32_t, WideString_Grow, (Grow_WideStr54d270 *self, uint32_t size)) {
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
