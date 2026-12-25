/* String copy */
#include "../types/font.h"

/* converts an ANSI string to UTF-16 into a buffer, returns S_OK or E_FAIL */
GAME_FN(0x401c70, CDECLCALL, uint32_t, String_AnsiToWide, (uint16_t *dst, const char *src, int32_t dstCount)) {
    if (dst == NULL || src == NULL || dstCount < 1)
        return 0x80070057u;

    uint32_t converted = WIN32(MultiByteToWideChar, 0, 0, src, 0xffffffffu, dst, dstCount);

    dst[dstCount - 1] = 0;
    return (converted != 0) ? 0u : 0x80004005u;
}

/* converts a UTF-16 string to the ANSI code page into a buffer, returns HRESULT */
GAME_FN(0x401cc0, CDECLCALL, uint32_t, String_WideToAnsi, (uint8_t *out, const uint16_t *in, int32_t count)) {
    if (out == NULL || in == NULL || count < 1)
        return 0x80070057u;

    uint32_t converted = WIN32(WideCharToMultiByte, 0, 0, in, 0xffffffffu, out, count, 0, 0);

    out[count - 1] = 0;
    return (converted != 0) ? 0u : 0x80004005u;
}

/* validates three arguments and forwards them to String_AnsiToWide, else returns E_INVALIDARG */
GAME_FN(0x401d10, CDECLCALL, uint32_t, String_AnsiToWideChecked, (uint16_t *dst, const char *src, int32_t count)) {
    if (dst == NULL || src == NULL || count < 1)
        return 0x80070057u;
    return CALL(String_AnsiToWide, dst, src, count);
}

/* validates arguments and forwards to the worker routine, returning E_INVALIDARG on bad input */
GAME_FN(0x401d40, CDECLCALL, uint32_t, String_WideToAnsiChecked, (uint32_t out, uint32_t in, int32_t count)) {
    if (out != 0 && in != 0 && count >= 1) {
        return CALL(String_WideToAnsi, out, in, count);
    }
    return 0x80070057;
}

/* releases a reference-counted string buffer and clears the owning fields */
GAME_FN(0x402850, THISCALL, void, String_Tidy, (String *self, uint8_t release)) {
    if (release != 0) {
        uint8_t *text = (uint8_t *)self->text;
        if (text != NULL) {
            uint8_t users = text[-1];
            if (users == 0 || users == 0xff) {
                CALL(Mem_Free, text - 1);
            } else {
                text[-1] = (uint8_t)(users - 1);
            }
        }
    }
    self->text = NULL;
    self->length = 0;
    self->room = 0;
}

/* std::string-style append(src, n) on a ref-counted string */
GAME_FN(0x4028a0, THISCALL, uint32_t, String_AppendN, (String *self, uint8_t *src, uint32_t n)) {
    if (!(String_NoPosition - self->length > n))
        CALL(String_ThrowLengthError);
    if (n == 0)
        return (uint32_t)(uintptr_t)self;

    uint32_t newlen = n + self->length;
    if (newlen > 0xfffffffd)
        CALL(String_ThrowLengthError);

    uint8_t *text = (uint8_t *)self->text;
    uint8_t users;
    if (text == NULL || (users = text[-1]) == 0 || users == 0xff) {
        if (newlen == 0) {
            if (text == NULL)
                return (uint32_t)(uintptr_t)self;
            CALL(String_SetLength, self, 0);
            return (uint32_t)(uintptr_t)self;
        }
        if (self->room < newlen)
            CALL(String_Grow, self, newlen);
    } else {
        if (newlen == 0) {
            text[-1] = (uint8_t)(users - 1);
            String_Reset(self);
            return (uint32_t)(uintptr_t)self;
        }
        CALL(String_Grow, self, newlen);
    }

    uint8_t *dst = (uint8_t *)self->text + self->length;
    for (uint32_t i = n >> 2; i != 0; i--) {
        *(uint32_t *)dst = *(uint32_t *)src;
        src += 4;
        dst += 4;
    }
    for (uint32_t i = n & 3; i != 0; i--)
        *dst++ = *src++;
    text = (uint8_t *)self->text;
    self->length = newlen;
    text[newlen] = 0;
    return (uint32_t)(uintptr_t)self;
}

/* stores a length and NUL-terminates the string buffer at that position */
GAME_FN(0x402960, THISCALL, void, String_SetLength, (String *self, uint32_t len))
{
    self->length = len;
    self->text[len] = 0;
}

/* CString-style AllocBuffer: make room for len characters, letting go of the buffer when this string holds the only reference */
GAME_FN(0x402980, THISCALL, uint8_t, String_Reserve, (String *self, uint32_t len, uint32_t exact)) {
    uint8_t *text;
    uint8_t c;
    uint8_t flag = (uint8_t)exact;

    if (len > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }
    text = (uint8_t *)self->text;

    /* a buffer shared through a real reference count: copy it on write, or drop it */
    if (text != 0 && text[-1] != 0 && text[-1] != 0xff) {
        if (len != 0) {
            CALL(String_Grow, self, len);
            return 1;
        }
        text[-1] = (uint8_t)(text[-1] - 1);
        String_Reset(self);
        return 0;
    }

    if (len == 0) {
        if (flag == 0) {
            if (text != 0) {
                self->length = 0;
                *text = 0;
            }
            return 0;
        }
        if (text != 0) {
            c = text[-1];
            if (c != 0 && c != 0xff) {
                text[-1] = (uint8_t)(c - 1);
                String_Reset(self);
                return 0;
            }
            CALL(Mem_Free, text - 1);
        }
        String_Reset(self);
        return 0;
    }

    if (flag != 0) {
        uint32_t cap = self->room;
        if (cap <= 0x1f && cap >= len) {
            return 1;
        }
        if (text != 0) {
            c = text[-1];
            if (c != 0 && c != 0xff) {
                text[-1] = (uint8_t)(c - 1);
                String_Reset(self);
                CALL(String_Grow, self, len);
                return 1;
            }
            CALL(Mem_Free, text - 1);
        }
        String_Reset(self);
        CALL(String_Grow, self, len);
        return 1;
    }

    if (self->room >= len) {
        return 1;
    }
    CALL(String_Grow, self, len);
    return 1;
}

/* std::string (VC6) _Copy(size): moves the text into a bigger buffer and drops the old one.
   The byte in front of the text counts how many other strings share it. */
typedef struct {
    uint8_t alloc;
    uint8_t unused[3];
    uint8_t *text;
    uint32_t length;
    uint32_t capacity;
} StdString;
_Static_assert(offsetof(StdString, text) == 4 && offsetof(StdString, capacity) == 0xc, "StdString");

GAME_FN(0x402aa0, THISCALL, void, String_Grow, (StdString *self, uint32_t size)) {
    uint32_t capacity = size | 0x1f;
    if (capacity > 0xfffffffd)
        capacity = size;
    int32_t bytes = (int32_t)(capacity + 2);
    uint8_t *buffer = (uint8_t *)CALL(Mem_Alloc, bytes < 0 ? 0 : bytes);

    uint32_t length = self->length;
    if (length > capacity)
        length = capacity;
    for (uint32_t i = 0; i < length; i++)
        buffer[1 + i] = self->text[i];

    length = self->length;
    if (self->text) {
        uint8_t shared = self->text[-1];
        if (shared == 0 || shared == 0xff)
            CALL(Mem_Free, self->text - 1);
        else
            self->text[-1] = shared - 1;
    }

    self->text = buffer + 1;
    self->length = 0;
    buffer[0] = 0;
    self->capacity = capacity;
    if (length > capacity)
        length = capacity;
    self->length = length;
    self->text[length] = 0;
}

/* builds a String holding the decimal text of a 64-bit number, with a4's low byte as its initial allocator byte */
GAME_FN(0x402fb0, CDECLCALL, uint8_t *, String_FromInt64, (uint8_t *out, uint32_t value, uint32_t value_hi, uint32_t width))
{
    String tmp;
    String *result = (String *)out;

    tmp.alloc = (uint8_t)width;
    String_Reset(&tmp);
    CALL(Int64_ToStringPadded, value, value_hi, (uint32_t)&tmp, width);

    result->alloc = tmp.alloc;
    String_Reset(result);
    CALL(String_AssignSub, out, (uint32_t)&tmp, 0, String_NoPosition);
    Text_Release(tmp.text);
    return out;
}

/* std::string::assign(str, pos, n) as Visual C++ 6 had it: a whole string shares the other's buffer */
GAME_FN(0x403f40, THISCALL, uint32_t, String_AssignSub, (uint32_t self, uint32_t str, uint32_t pos, uint32_t n)) {
    String *to = (String *)self;
    String *from = (String *)str;
    uint32_t count, length;
    if (from->length < pos) {
        CALL(String_ThrowOutOfRange);
    }
    count = from->length - pos;
    if (n < count) count = n;

    if (self == str) {
        uint32_t end, tail, k, p, new_length;
        uint32_t npos = String_NoPosition;
        end = count + pos;
        if (to->length < end) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, self);
        tail = to->length - end;
        k = npos;
        if (tail < k) k = tail;
        if (k != 0) {
            p = (uint32_t)to->text + end;
            CALL(Mem_MoveBytes, p, p + k, tail - k);
            new_length = to->length - k;
            if ((uint8_t)CALL(String_Reserve, self, new_length, 0)) {
                to->length = new_length;
                to->text[new_length] = 0;
            }
        }
        k = pos;
        CALL(Str_Unshare, self);
        length = to->length;
        if (length < pos) k = length;
        if (k == 0) return self;
        p = (uint32_t)to->text;
        CALL(Mem_MoveBytes, p, p + k, length - k);
        new_length = to->length - k;
        if ((uint8_t)CALL(String_Reserve, self, new_length, 0)) {
            CALL(String_SetLength, self, new_length);
        }
        return self;
    }

    if (count != 0 && count == from->length) {
        uint32_t src = (uint32_t)from->text;
        uint32_t dst;
        if (src == 0) src = ADDR(String_Empty);
        if (((uint8_t *)src)[-1] < 0xfe) {
            dst = (uint32_t)to->text;
            if (dst != 0) {
                uint8_t users = ((uint8_t *)dst)[-1];
                if (users == 0 || users == 0xff) {
                    CALL(Mem_Free, dst - 1);
                } else {
                    ((uint8_t *)dst)[-1] = (uint8_t)(users - 1);
                }
            }
            String_Reset(to);
            src = (uint32_t)from->text;
            if (src == 0) src = ADDR(String_Empty);
            to->text = (char *)src;
            to->length = from->length;
            to->room = from->room;
            ((uint8_t *)src)[-1]++;
            return self;
        }
    }

    if ((uint32_t)CALL(String_MaxSize) < count) {
        CALL(String_ThrowLengthError);
    }
    {
        uint32_t text = (uint32_t)to->text;
        int shared = 0;
        if (text != 0) {
            uint8_t users = ((uint8_t *)text)[-1];
            if (users != 0 && users != 0xff) shared = 1;
        }
        if (!shared) {
            if (count == 0) {
                CALL(String_Tidy, self, 1);
                return self;
            }
            if (!(to->room < 0x20 && count <= to->room)) {
                CALL(String_Tidy, self, 1);
                CALL(String_Grow, self, count);
            }
        } else {
            if (count == 0) {
                ((uint8_t *)text)[-1]--;
                CALL(String_Tidy, self, 0);
                return self;
            }
            CALL(String_Grow, self, count);
        }
    }
    {
        uint32_t src = (uint32_t)from->text;
        uint32_t dst, i;
        if (src == 0) src = ADDR(String_Empty);
        src += pos;
        dst = (uint32_t)to->text;
        for (i = 0; i < count; i++) {
            FIELD(uint8_t, dst, i) = FIELD(uint8_t, src, i);
        }
        to->length = count;
        to->text[count] = 0;
    }
    return self;
}

/* std::string::append(const string &str, size_t pos, size_t n) (MSVC 6 refcounted basic_string) */
GAME_FN(0x404140, THISCALL, uint32_t, String_AppendSub, (String *self, String *str, uint32_t pos, uint32_t n)) {
    if (str->length < pos) {
        CALL(String_ThrowOutOfRange);
    }
    uint32_t rem = str->length - pos;
    if (rem < n) n = rem;
    if (String_NoPosition - self->length <= n) {
        CALL(String_ThrowLengthError);
    }
    if (n == 0) return (uint32_t)self;
    uint32_t newlen = self->length + n;
    if (newlen > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }
    uint8_t *text = (uint8_t *)self->text;
    if (text == 0 || text[-1] == 0 || text[-1] == 0xff) {
        if (newlen == 0) {
            if (text == 0) return (uint32_t)self;
            self->length = 0;
            *text = 0;
            return (uint32_t)self;
        }
        if (self->room < newlen) {
            CALL(String_Grow, self, newlen);
        }
    } else {
        if (newlen == 0) {
            text[-1]--;
            CALL(String_Tidy, self, 0);
            return (uint32_t)self;
        }
        CALL(String_Grow, self, newlen);
    }
    const uint8_t *src = (const uint8_t *)String_Text(str) + pos;
    uint8_t *dst = (uint8_t *)self->text + self->length;
    uint32_t count = n >> 2;
    for (uint32_t i = 0; i < count; i++) {
        *(uint32_t *)dst = *(const uint32_t *)src;
        dst += 4;
        src += 4;
    }
    count = n & 3;
    for (uint32_t i = 0; i < count; i++) {
        *dst++ = *src++;
    }
    self->length = newlen;
    self->text[newlen] = 0;
    return (uint32_t)self;
}

/* returns -3 (0xfffffffd) */
GAME_FN(0x404220, CDECLCALL, int32_t, String_MaxSize, (void)) {
    return -3;
}

/* copy-on-write string: detach from a shared buffer by making a private copy of the contents */
GAME_FN(0x404230, THISCALL, void, Str_Unshare, (String *self)) {
    uint8_t *src = (uint8_t *)self->text;
    if (src == 0) return;
    uint8_t refcount = src[-1];
    if (refcount == 0 || refcount == 0xff) return;
    src[-1] = refcount - 1;
    self->text = 0;
    self->length = 0;
    self->room = 0;

    uint32_t len = 0;
    uint8_t *p = src;
    while (*p++ != 0) len++;

    if (len > 0xfffffffdu) {
        CALL(String_ThrowLengthError);
    }

    uint8_t *text = (uint8_t *)self->text;
    if (text == 0 || text[-1] == 0 || text[-1] == 0xff) {
        if (len == 0) {
            CALL(String_Tidy, self, 1);
            return;
        }
        if (self->room > 0x1f || self->room < len) {
            CALL(String_Tidy, self, 1);
            CALL(String_Grow, self, len);
        }
    } else {
        if (len == 0) {
            text[-1]--;
            CALL(String_Tidy, self, 0);
            return;
        }
        CALL(String_Grow, self, len);
    }

    uint8_t *dst = (uint8_t *)self->text;
    for (uint32_t i = 0; i < len; i++) dst[i] = src[i];
    self->length = len;
    self->text[len] = 0;
}

/* operator+(const string&, const char*): builds a temp copy of src, appends str, copy-constructs the result into dst, releases the temp */
GAME_FN(0x404300, CDECLCALL, uint32_t, String_ConcatCStr, (String *dst, String *src, const char *str)) {
    String temp;        /* a copy of src: refcount byte, text, length, room */
    uint32_t addLen, newLen;
    const char *end;

    temp.alloc = src->alloc;
    String_Reset(&temp);
    CALL(String_AssignSub, &temp, src, 0, String_NoPosition);

    end = str;
    while (*end) end++;
    addLen = (uint32_t)(end - str);
    if (0xffffffffu - temp.length <= addLen) {
        CALL(String_ThrowLengthError);
    }
    if (addLen > 0) {
        newLen = temp.length + addLen;
        if ((uint8_t)CALL(String_Reserve, &temp, newLen, 0)) {
            char *tail = temp.text + temp.length;
            uint32_t i;
            for (i = 0; i < addLen; i++) tail[i] = str[i];
            temp.length = newLen;
            temp.text[newLen] = 0;
        }
    }

    dst->alloc = temp.alloc;
    String_Reset(dst);
    CALL(String_AssignSub, dst, &temp, 0, String_NoPosition);

    if (temp.text != 0) {
        uint8_t *users = (uint8_t *)temp.text - 1;
        uint8_t count = *users;
        if (count != 0 && count != 0xff) {
            *users = (uint8_t)(count - 1);
            return (uint32_t)dst;
        }
        CALL(Mem_Free, users);
    }
    return (uint32_t)dst;
}

/* basic_string-style constructor: copies a C string into the string object, taking the allocator byte from the second argument */
GAME_FN(0x40e960, THISCALL, uint8_t *, String_Construct, (String *self, const char *src, uint8_t *alloc)) {
    uint32_t len;
    const char *scan;
    uint32_t room;
    uint8_t *dst;
    uint32_t i;
    uint32_t users;

    self->alloc = *alloc;
    String_Reset(self);

    scan = src;
    len = 0;
    while (*scan++ != 0) len++;
    if (len > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }

    {
        uint8_t *text = (uint8_t *)self->text;
        int needAlloc = 0;
        if (text == NULL || (users = text[-1]) == 0 || users == 0xff) {
            /* not holding a shared buffer: keep it only if it is small and long enough */
            if (len == 0) {
                CALL(String_Tidy, self, 1);
                return (uint8_t *)self;
            }
            room = self->room;
            if (!(room <= 0x1f && room >= len)) {
                CALL(String_Tidy, self, 1);
                needAlloc = 1;
            }
        } else {
            if (len == 0) {
                text[-1] = (uint8_t)(users - 1);
                CALL(String_Tidy, self, 0);
                return (uint8_t *)self;
            }
            needAlloc = 1;
        }
        if (needAlloc) {
            CALL(String_Grow, self, len);
        }
    }

    dst = (uint8_t *)self->text;
    for (i = 0; i < len; i++) {
        dst[i] = (uint8_t)src[i];
    }
    self->length = len;
    self->text[len] = 0;
    return (uint8_t *)self;
}

/* copy-constructs a refcounted string into out using allocator byte from src, appending src's text */
GAME_FN(0x40eed0, CDECLCALL, uint32_t, String_Concat, (String *out, String *alloc, uint32_t *src)) {
    String str;
    str.alloc = alloc->alloc;
    String_Reset(&str);
    CALL(String_AssignSub, &str, alloc, 0, String_NoPosition);
    uint32_t count = src[2];
    if (count >= ~str.length) {
        CALL(String_ThrowLengthError);
    }
    if (count > 0) {
        uint32_t newlen = str.length + count;
        if ((uint8_t)CALL(String_Reserve, &str, newlen, 0) != 0) {
            const char *text = (const char *)src[1];
            char *dest;
            uint32_t i;
            if (!text) text = (const char *)ADDR(String_Empty);
            dest = str.text + str.length;
            for (i = 0; i < count; i++) dest[i] = text[i];
            str.length = newlen;
            str.text[newlen] = 0;
        }
    }
    out->alloc = str.alloc;
    String_Reset(out);
    CALL(String_AssignSub, out, &str, 0, String_NoPosition);
    uint8_t *p = (uint8_t *)str.text;
    if (p) {
        uint8_t users = p[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            p[-1] = (uint8_t)(users - 1);
        }
    }
    return (uint32_t)out;
}

/* assigns a refcounted string buffer to *this, sharing the source buffer when possible */
GAME_FN(0x40fef0, THISCALL, void, String_AssignValue, (String *self, uint32_t result, uint8_t *src, uint32_t len, uint32_t extra)) {
    uint32_t no_position = String_NoPosition;
    uint32_t count = len;
    (void)result;

    if (no_position < count) count = no_position;

    if ((uint8_t *)self == (uint8_t *)guest_frame() + 0x20) {
        if (self->length < count) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, self);
        uint32_t tail = self->length - count;
        uint32_t keep = no_position;
        if (tail < keep) keep = tail;
        if (keep != 0) {
            uint8_t *base = (uint8_t *)self->text + count;
            CALL(Mem_MoveBytes, base, base + keep, tail - keep);
            uint32_t new_length = self->length - keep;
            if ((uint8_t)CALL(String_Reserve, self, new_length, 0) != 0) {
                CALL(String_SetLength, self, new_length);
            }
        }
        CALL(String_Erase, self, 0, 0);
    } else {
        int do_copy = 1;
        if (count != 0 && count == len) {
            uint8_t *text = src ? src : (uint8_t *)ADDR(String_Empty);
            if (text[-1] < 0xfe) {
                CALL(String_Tidy, self, 1);
                text = src ? src : (uint8_t *)ADDR(String_Empty);
                self->text = (char *)text;
                self->length = len;
                self->room = extra;
                text[-1]++;
                do_copy = 0;
            }
        }
        if (do_copy) {
            if ((uint8_t)CALL(String_Reserve, self, count, 1) != 0) {
                uint8_t *from = src ? src : (uint8_t *)ADDR(String_Empty);
                uint8_t *to = (uint8_t *)self->text;
                uint32_t i;
                for (i = count >> 2; i != 0; i--) {
                    *(uint32_t *)to = *(uint32_t *)from;
                    from += 4;
                    to += 4;
                }
                for (i = count & 3; i != 0; i--) *to++ = *from++;
                CALL(String_SetLength, self, count);
            }
        }
    }

    if (src != 0) {
        uint8_t users = src[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (uint32_t)(src - 1));
        } else {
            src[-1] = (uint8_t)(users - 1);
        }
    }
}

/* std::string::find(const char *s, size_type pos, size_type n) */
GAME_FN(0x4127a0, THISCALL, uint32_t, String_Find, (String *self, const char *s, uint32_t pos, uint32_t n)) {
    if (n == 0 && pos <= self->length) {
        return pos;
    }
    uint32_t len = self->length;
    if (pos < len && n <= len - pos) {
        uint32_t count = (len - pos) + (1 - n);
        const char *p = self->text + pos;
        for (;;) {
            const char *found = (const char *)CALL(Mem_FindByte, p, (int32_t)(int8_t)*s, count);
            if (found == NULL) {
                break;
            }
            int eq = 1;
            for (uint32_t i = 0; i < n; i++) {
                if (found[i] != s[i]) {
                    eq = 0;
                    break;
                }
            }
            if (eq) {
                return (uint32_t)found - (uint32_t)self->text;
            }
            count = (uint32_t)p - (uint32_t)found + count - 1;
            p = found + 1;
        }
    }
    return String_NoPosition;
}

/* std::string-style assign(const char *src, size_t n) on a ref-counted string */
GAME_FN(0x412b10, THISCALL, uint32_t, String_AssignN, (uint32_t self, const uint8_t *src, uint32_t n)) {
    String *s = (String *)(uintptr_t)self;
    uint8_t *text;
    uint8_t users;
    uint32_t *dst32;
    const uint32_t *src32;
    uint8_t *dst8;
    const uint8_t *src8;
    uint32_t words, rest;

    if (n > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }
    text = (uint8_t *)s->text;
    if (text == NULL || (users = text[-1]) == 0 || users == 0xff) {
        if (n == 0) {
            CALL(String_Tidy, self, 1);
            return self;
        }
        if (!(s->room <= 0x1f && n <= s->room)) {
            CALL(String_Tidy, self, 1);
            CALL(String_Grow, self, n);
        }
    } else {
        if (n == 0) {
            text[-1] = (uint8_t)(users - 1);
            s->text = NULL;
            s->length = 0;
            s->room = 0;
            return self;
        }
        CALL(String_Grow, self, n);
    }
    dst32 = (uint32_t *)s->text;
    src32 = (const uint32_t *)src;
    for (words = n >> 2; words != 0; words--) {
        *dst32++ = *src32++;
    }
    dst8 = (uint8_t *)dst32;
    src8 = (const uint8_t *)src32;
    for (rest = n & 3; rest != 0; rest--) {
        *dst8++ = *src8++;
    }
    s->length = n;
    s->text[n] = 0;
    return self;
}

/* string erase(pos, n): removes n chars at pos, copy-on-write aware; returns this */
GAME_FN(0x412bb0, THISCALL, uint32_t, String_Erase, (uint32_t self, uint32_t pos, uint32_t n)) {
    String *s = (String *)(uintptr_t)self;
    char *text;
    uint32_t len, rem;

    if (s->length < pos) {
        CALL(String_ThrowOutOfRange);
    }
    text = s->text;
    if (text != NULL && text[-1] != 0 && (uint8_t)text[-1] != 0xff) {
        uint32_t i;
        text[-1] = text[-1] - 1;
        s->text = NULL;
        s->length = 0;
        s->room = 0;
        len = 0;
        while (text[len] != 0) len++;
        if ((uint8_t)CALL(String_Reserve, self, len, 1) != 0) {
            char *dst = s->text;
            for (i = 0; i < len; i++) dst[i] = text[i];
            CALL(String_SetLength, self, len);
        }
    }
    rem = s->length - pos;
    if (rem < n) n = rem;
    if (n == 0) return self;

    char *at = s->text + pos;
    CALL(Mem_MoveBytes, at, at + n, rem - n);
    rem = s->length - n;
    if (rem > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }
    text = s->text;
    if (text != NULL && text[-1] != 0 && (uint8_t)text[-1] != 0xff) {
        if (rem == 0) {
            text[-1] = text[-1] - 1;
            CALL(String_Tidy, self, 0);
            return self;
        }
        CALL(String_Grow, self, rem);
    } else {
        if (rem == 0) {
            if (text == NULL) return self;
            s->length = 0;
            text[0] = 0;
            return self;
        }
        if (s->room < rem) {
            CALL(String_Grow, self, rem);
        }
    }
    s->length = rem;
    s->text[rem] = 0;
    return self;
}

/* compares the string against a NUL-terminated C string; returns -1, 0 or 1 */
GAME_FN(0x4138f0, THISCALL, int32_t, String_CompareCStr, (String *self, const uint8_t *str)) {
    const uint8_t *data = (const uint8_t *)self->text;
    uint32_t len = self->length;
    uint32_t str_len = 0;
    while (str[str_len] != 0) str_len++;
    uint32_t shared = (len < str_len) ? len : str_len;
    for (uint32_t i = 0; i < shared; i++) {
        if (data[i] != str[i]) {
            return (data[i] < str[i]) ? -1 : 1;
        }
    }
    if (len < str_len) return -1;
    return (len != str_len) ? 1 : 0;
}

/* std::string-style substr(dest, pos, n): builds the substring into dest, sharing the buffer when it spans the whole string */
GAME_FN(0x421d20, THISCALL, uint32_t, String_Substr, (String *self, String *dest, uint32_t pos, uint32_t n)) {
    dest->alloc = (uint8_t)(uint32_t)dest;
    String_Reset(dest);
    if (self->length < pos) {
        CALL(String_ThrowOutOfRange);
    }
    uint32_t count = self->length - pos;
    if (n < count) count = n;

    if (dest == self) {
        uint32_t keep = String_NoPosition;
        count += pos;
        if (dest->length < count) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, dest);
        uint32_t tail = dest->length - count;
        if (tail < keep) keep = tail;
        if (keep != 0) {
            uint8_t *text = (uint8_t *)dest->text;
            CALL(Mem_MoveBytes, text + count, text + count + keep, tail - keep);
            uint32_t newLen = dest->length - keep;
            if (CALL(String_Reserve, dest, newLen, 0) & 0xff) {
                CALL(String_SetLength, dest, newLen);
            }
        }
        CALL(Str_Unshare, dest);
        uint32_t head = dest->length;
        count = pos < head ? pos : head;
        if (count != 0) {
            uint8_t *text = (uint8_t *)dest->text;
            CALL(Mem_MoveBytes, text, text + count, head - count);
            uint32_t newLen = dest->length - count;
            if (CALL(String_Reserve, dest, newLen, 0) & 0xff) {
                CALL(String_SetLength, dest, newLen);
            }
        }
        return (uint32_t)dest;
    }

    if (count != 0 && count == self->length) {
        uint8_t *text = (uint8_t *)String_Text(self);
        if (text[-1] < 0xfe) {
            CALL(String_Tidy, dest, 1);
            text = (uint8_t *)String_Text(self);
            dest->text = (char *)text;
            dest->length = self->length;
            dest->room = self->room;
            text[-1]++;
            return (uint32_t)dest;
        }
    }
    if (CALL(String_Reserve, dest, count, 1) & 0xff) {
        const uint8_t *src = (uint8_t *)String_Text(self) + pos;
        uint8_t *out = (uint8_t *)dest->text;
        for (uint32_t i = 0; i < count; i++) out[i] = src[i];
        dest->length = count;
        dest->text[count] = 0;
    }
    return (uint32_t)dest;
}

/* std::string::rfind(const char *s, size_t pos, size_t n) */
GAME_FN(0x4220c0, THISCALL, uint32_t, String_RFind, (String *self, const char *s, uint32_t pos, uint32_t n)) {
    uint32_t size = self->length;
    if (n == 0) {
        if (pos >= size) return size;
        return pos;
    }
    if (n > size) return String_NoPosition;

    char *base = self->text;
    uint32_t start = size - n;
    if (pos < start) start = pos;
    for (char *p = base + start; ; p--) {
        if (*p == s[0]) {
            uint32_t i = 0;
            while (i < n && p[i] == s[i]) i++;
            if (i == n) return (uint32_t)(p - base);
        }
        if (p == base) return String_NoPosition;
    }
}

/* std::string::append(count, ch): appends count copies of ch, unsharing copy-on-write buffers as needed */
GAME_FN(0x43c200, THISCALL, String *, String_AppendFill, (String *self, uint32_t count, uint32_t ch)) {
    if (String_NoPosition - self->length <= count)
        CALL(String_ThrowLengthError);
    if (count == 0)
        return self;
    uint32_t new_length = self->length + count;
    if (new_length > 0xfffffffdu)
        CALL(String_ThrowLengthError);

    int unshared = 1;
    if (self->text != NULL) {
        uint8_t users = self->text[-1];
        if (users != 0 && users != 0xff) {
            if (new_length == 0) {
                self->text[-1] = (uint8_t)(users - 1);
                self->text = NULL;
                self->length = 0;
                self->room = 0;
                return self;
            }
            CALL(String_Grow, self, new_length);
            unshared = 0;
        }
    }
    if (unshared) {
        if (new_length == 0) {
            if (self->text == NULL)
                return self;
            CALL(String_SetLength, self, 0);
            return self;
        }
        if (self->room < new_length)
            CALL(String_Grow, self, new_length);
    }

    char fill = (char)ch;
    char *dst = self->text + self->length;
    for (uint32_t i = 0; i < count; i++)
        dst[i] = fill;
    char *text = self->text;
    self->length = new_length;
    text[new_length] = 0;
    return self;
}

/* std::string-style copy constructor (MSVC 6 basic_string): refcounted share when possible, else allocate and copy */
GAME_FN(0x448b00, THISCALL, String *, String_CopyConstruct, (String *self, String *src)) {
    uint32_t count, limit, source_length, tail;
    uint8_t *text;

    self->alloc = src->alloc;
    self->text = NULL;
    self->length = 0;
    self->room = 0;
    limit = String_NoPosition;
    source_length = src->length;
    count = source_length;
    if (limit < count)
        count = limit;

    if (self == src) {
        if (count != 0)
            CALL(String_ThrowOutOfRange);
        CALL(Str_Unshare, self);
        tail = self->length - count;
        if (tail < limit)
            limit = tail;
        if (limit != 0) {
            uint8_t *base = (uint8_t *)self->text + count;
            CALL(Mem_MoveBytes, base, base + limit, tail - limit);
            count = self->length - limit;
            if ((uint8_t)CALL(String_Reserve, self, count, 0) != 0)
                CALL(String_SetLength, self, count);
        }
        CALL(Str_Unshare, self);
        return self;
    }

    if (count != 0 && count == source_length) {
        text = (uint8_t *)src->text;
        if (text == NULL)
            text = (uint8_t *)ADDR(String_Empty);
        if (text[-1] < 0xfe) {
            self->text = NULL;
            self->length = 0;
            self->room = 0;
            text = (uint8_t *)src->text;
            if (text == NULL)
                text = (uint8_t *)ADDR(String_Empty);
            self->text = (char *)text;
            self->length = src->length;
            self->room = src->room;
            text[-1] = (uint8_t)(text[-1] + 1);
            return self;
        }
    }

    if ((uint8_t)CALL(String_Reserve, self, count, 1) != 0) {
        uint8_t *from = (uint8_t *)src->text;
        uint8_t *to;
        uint32_t i;
        if (from == NULL)
            from = (uint8_t *)ADDR(String_Empty);
        to = (uint8_t *)self->text;
        for (i = 0; i < count; i++)
            to[i] = from[i];
        CALL(String_SetLength, self, count);
    }
    return self;
}

/* Unshares the text and marks it as not to be shared. */
GAME_FN(0x44ee30, THISCALL, void, String_Freeze, (String *self)) {
    uint8_t *text = (uint8_t *)self->text;
    if (text != NULL && text[-1] != 0 && text[-1] != 0xff) {
        uint32_t len = self->length;
        if (len > 0xfffffffdu) {
            CALL(String_ThrowLengthError);
        }
        text = (uint8_t *)self->text;
        if (text != NULL && text[-1] != 0 && text[-1] != 0xff) {
            if (len == 0) {
                text[-1]--;
                self->text = NULL;
                self->length = 0;
                self->room = 0;
            } else {
                CALL(String_Grow, self, len);
            }
        } else if (len == 0) {
            if (text != NULL) {
                CALL(String_SetLength, self, 0);
            }
        } else if (self->room < len) {
            CALL(String_Grow, self, len);
        }
    }
    text = (uint8_t *)self->text;
    if (text != NULL) {
        text[-1] = 0xff;
    }
}

/* releases two reference-counted strings (refcount byte precedes each string) */
GAME_FN(0x45b300, STDCALL, uint32_t, String_ReleasePair, (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9)) {
    if (a2 != 0) {
        uint8_t *p = (uint8_t *)a2;
        uint8_t c = p[-1];
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, (uint32_t)(p - 1));
        } else {
            p[-1] = (uint8_t)(c - 1);
        }
    }
    if (a6 != 0) {
        uint8_t *p = (uint8_t *)a6;
        uint8_t c = p[-1];
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, (uint32_t)(p - 1));
        } else {
            p[-1] = (uint8_t)(c - 1);
            return 1;
        }
    }
    return 1;
}

/* std::string-style compare(pos, n, s, len): compares a substring against a buffer */
GAME_FN(0x4796e0, THISCALL, uint32_t, String_CompareSub, (String *self, uint32_t pos, uint32_t n, const uint8_t *s, uint32_t len)) {
    if (self->length < pos) {
        CALL(String_ThrowOutOfRange);
    }
    uint32_t avail = self->length - pos;
    if (avail < n) {
        n = avail;
    }
    uint32_t count = (n < len) ? n : len;
    const uint8_t *p = self->text ? (const uint8_t *)self->text + pos : (const uint8_t *)0;
    uint32_t res = 0;
    while (count != 0) {
        uint8_t a = *p, b = *s;
        if (a != b) {
            res = (a < b) ? 0xffffffffu : 1u;
            break;
        }
        p++;
        s++;
        count--;
    }
    if (res != 0) {
        return res;
    }
    if (n < len) {
        return 0xffffffffu;
    }
    return (n != len) ? 1u : 0u;
}

/* returns where character i of the string lives, detaching it from other users first */
static uint32_t String_GetElemPtr(String *s, uint32_t i, uint32_t len) {
    if (len < i || s->text == NULL) {
        return ADDR(String_Empty);
    }

    uint8_t users = ((uint8_t *)s->text)[-1];
    if (users != 0 && users != 0xff) {
        uint32_t max_size = CALL_THIS(AT_String_MaxSize, s);
        if (max_size < len) {
            CALL(String_ThrowLengthError);
        }

        char *text = s->text;
        if (text != NULL) {
            uint8_t ref = ((uint8_t *)text)[-1];
            if (ref != 0 && ref != 0xff) {
                if (len == 0) {
                    ((uint8_t *)text)[-1] = (uint8_t)(ref - 1);
                    CALL(String_Tidy, s, 0);
                } else {
                    CALL(String_Grow, s, len);
                }
            } else {
                if (len == 0) {
                    CALL(String_SetLength, s, 0);
                } else if (s->room < len) {
                    CALL(String_Grow, s, len);
                }
            }
        } else {
            if (len != 0 && s->room < len) {
                CALL(String_Grow, s, len);
            }
        }
    }

    if (s->text != NULL) {
        ((uint8_t *)s->text)[-1] = 0xff;
    }
    return (uint32_t)s->text + i;
}

/* maps bytes 0xC0-0xFF in the string through a 64-entry table, so accented letters become plain ones */
GAME_FN(0x47a060, CDECLCALL, uint32_t, String_StripAccents, (String *self)) {
    uint16_t table[64] = {
        0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x43,
        0x45, 0x45, 0x45, 0x45, 0x49, 0x49, 0x49, 0x49,
        0x44, 0x4e, 0x4f, 0x4f, 0x4f, 0x4f, 0x4f, 0x00,
        0x00, 0x55, 0x55, 0x55, 0x55, 0x59, 0x50, 0x53,
        0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x63,
        0x65, 0x65, 0x65, 0x65, 0x69, 0x69, 0x69, 0x69,
        0x64, 0x6e, 0x6f, 0x6f, 0x6f, 0x6f, 0x6f, 0x00,
        0x00, 0x75, 0x75, 0x75, 0x75, 0x79, 0x70, 0x79
    };

    uint32_t result = 0x79;
    uint32_t len = self->length;
    if ((int32_t)len <= 0) {
        return result;
    }

    uint32_t i = 0;
    do {
        uint8_t *place = (uint8_t *)String_GetElemPtr(self, i, len);
        uint8_t c = *place;
        result = ((uint32_t)place & 0xffffff00u) | (uint32_t)c;

        if (c >= 0xc0) {
            len = self->length;
            uint8_t *mapped = (uint8_t *)String_GetElemPtr(self, i, len);
            *mapped = (uint8_t)table[c - 0xc0];
            result = (uint32_t)mapped;
        }

        len = self->length;
        i++;
    } while ((int32_t)len > (int32_t)i);

    return result;
}

typedef struct Holder Holder;

struct Holder {
    uint32_t field_00;   /* 0x00 */
    uint32_t field_04;   /* 0x04 */
    uint8_t *data;       /* 0x08  points just past a refcount byte at data[-1] */
    uint32_t field_0c;   /* 0x0c */
    uint32_t field_10;   /* 0x10 */
};
_Static_assert(offsetof(Holder, data) == 8 && offsetof(Holder, field_0c) == 0xc &&
               offsetof(Holder, field_10) == 0x10, "Holder");

/* Frees the string kept after the first word. */
GAME_FN(0x482db0, THISCALL, void, NamedEntry_Destruct, (Holder *self)) {
    Text_Release(self->data);
    self->data = NULL;
    self->field_0c = 0;
    self->field_10 = 0;
}

/* builds a string from a C string plus a substring of another string object into the hidden return object */
typedef struct GameString GameString;

struct GameString {
    uint8_t tag;         /* 0x00 */
    uint8_t pad[3];      /* 0x01 */
    uint32_t data;       /* 0x04 */
    uint32_t len;        /* 0x08 */
    uint32_t cap;        /* 0x0c */
};
_Static_assert(sizeof(GameString) == 0x10 &&
               offsetof(GameString, tag) == 0 &&
               offsetof(GameString, data) == 4 &&
               offsetof(GameString, len) == 8 &&
               offsetof(GameString, cap) == 0xc, "GameString");

GAME_FN(0x492990, CDECLCALL, uint32_t, String_ConcatCStrString, (uint32_t out_addr, uint32_t src_addr, uint32_t rhs_addr)) {
    GameString *out = (GameString *)out_addr;
    GameString *rhs = (GameString *)rhs_addr;
    uint8_t *src = (uint8_t *)src_addr;
    GameString tmp;
    uint32_t len;
    uint32_t rhs_len;

    tmp.tag = (uint8_t)src_addr;

    len = 0;
    while (src[len] != 0) {
        ++len;
    }

    tmp.data = 0;
    tmp.len = 0;
    tmp.cap = 0;

    if ((uint8_t)CALL(String_Reserve, &tmp, len, 1)) {
        uint32_t *d = (uint32_t *)tmp.data;
        const uint32_t *s = (const uint32_t *)src;
        uint32_t n = len >> 2;
        while (n != 0) {
            *d++ = *s++;
            --n;
        }
        uint8_t *d8 = (uint8_t *)d;
        const uint8_t *s8 = (const uint8_t *)s;
        n = len & 3;
        while (n != 0) {
            *d8++ = *s8++;
            --n;
        }
        CALL(String_SetLength, &tmp, len);
    }

    rhs_len = rhs->len;

    if ((uint32_t)(0xffffffffu - tmp.len) <= rhs_len) {
        CALL(String_ThrowLengthError);
    }

    if (rhs_len > 0) {
        uint32_t new_len = tmp.len + rhs_len;
        if ((uint8_t)CALL(String_Reserve, &tmp, new_len, 0)) {
            uint32_t saddr = rhs->data;
            uint32_t *d;
            const uint32_t *s;
            uint32_t n;
            uint8_t *d8;
            const uint8_t *s8;
            uint8_t *tail;

            if (saddr == 0) {
                saddr = ADDR(String_Empty);
            }

            d = (uint32_t *)(tmp.data + tmp.len);
            s = (const uint32_t *)saddr;
            n = rhs_len >> 2;
            while (n != 0) {
                *d++ = *s++;
                --n;
            }
            d8 = (uint8_t *)d;
            s8 = (const uint8_t *)s;
            n = rhs_len & 3;
            while (n != 0) {
                *d8++ = *s8++;
                --n;
            }

            tail = (uint8_t *)tmp.data;
            tmp.len = new_len;
            tail[new_len] = 0;
        }
    }

    out->tag = tmp.tag;
    out->data = 0;
    out->len = 0;
    out->cap = 0;

    CALL(String_AssignSub, out, &tmp, 0, String_NoPosition);

    if (tmp.data != 0) {
        uint8_t *hdr = (uint8_t *)tmp.data - 1;
        uint8_t ref = *hdr;
        if (ref != 0 && ref != 0xff) {
            *hdr = (uint8_t)(ref - 1);
        } else {
            CALL(Mem_Free, hdr);
        }
    }

    return out_addr;
}

/* releases one reference counted byte stored just before a string buffer, freeing it at zero/0xff */
GAME_FN(0x492cd0, STDCALL, uint32_t, String_ReleaseRef, (uint32_t a1, uint8_t *text, uint32_t a3, uint32_t a4)) {
    Text_Release(text);
    return 0;
}

/* In-place MBCS-aware lowercase of a ref-counted string object (copy-on-write first) */
GAME_FN(0x541e30, CDECLCALL, void, String_MakeLower, (String *self)) {
    /* if the text is still shared with another string, get a copy of our own first */
    uint8_t *text = (uint8_t *)self->text;
    if (text != NULL && text[-1] != 0 && text[-1] != 0xff) {
        uint32_t length = self->length;
        if (length > 0xfffffffd) {
            CALL(String_ThrowLengthError);
        }
        uint8_t *reloaded = (uint8_t *)self->text;
        if (reloaded != NULL && reloaded[-1] != 0 && reloaded[-1] != 0xff) {
            if (length == 0) {
                reloaded[-1]--;
                CALL(String_Tidy, self, length);
                goto frozen;
            }
            CALL(String_Grow, self, length);
        } else {
            if (length == 0) {
                if (reloaded != NULL) {
                    CALL(String_SetLength, self, length);
                }
            } else if (self->room < length) {
                CALL(String_Grow, self, length);
            }
        }
    }
frozen:
    /* from here on the text is ours alone */
    text = (uint8_t *)self->text;
    if (text != NULL) {
        text[-1] = 0xff;
    }
    uint8_t *pos = (uint8_t *)self->text;
    uint8_t lead = 0;   /* set after a lead byte, so its trail byte is left alone */
    for (;;) {
        text = (uint8_t *)self->text;
        if (text != NULL && text[-1] != 0 && text[-1] != 0xff) {
            CALL(String_Reserve, self, self->length, 0);
        }
        text = (uint8_t *)self->text;
        if (text != NULL) {
            text[-1] = 0xff;
        }
        text = (uint8_t *)self->text;
        uint8_t *end;
        if (text == NULL) {
            end = NULL;
        } else {
            end = text + self->length;
        }
        if (pos == end) break;
        if (lead) {
            lead = 0;
            pos++;
        } else {
            uint8_t c = *pos;
            if (Codepage_LeadByteFlags[c] & 4) {
                lead = 1;
                pos++;
            } else {
                lead = 0;
                *pos = (uint8_t)CALL(Crt_ToLower, (uint32_t)(int32_t)(int8_t)c);
                pos++;
            }
        }
    }
}

/* copies a string, appends a character when reserve succeeds, then initializes the output string from the copy */
typedef struct Str16 {
    uint8_t first;      /* 0x00 */
    uint8_t pad[3];     /* 0x01 */
    uint32_t data;      /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
} Str16;
_Static_assert(offsetof(Str16, data) == 0x04 &&
               offsetof(Str16, len) == 0x08 &&
               offsetof(Str16, cap) == 0x0c &&
               sizeof(Str16) == 0x10, "Str16");

typedef struct LocalStr {
    uint32_t prefix;    /* 0x00 */
    Str16 str;   /* 0x04 */
} LocalStr;
_Static_assert(offsetof(LocalStr, str) == 0x04, "LocalStr");

GAME_FN(0x5443b0, CDECLCALL, uint8_t *, String_CopyAppendChar,
        (uint8_t *param1, uint8_t *param2, uint32_t param3))
{
    LocalStr local;
    Str16 *s = &local.str;
    Str16 *out = (Str16 *)param1;
    uint32_t npos = String_NoPosition;
    uint8_t first = *param2;

    s->first = first;
    local.prefix = 0;
    s->data = 0;
    s->len = 0;
    s->cap = 0;

    CALL(String_AssignSub, s, param2, 0, npos);

    uint32_t max_len = String_NoPosition;
    if ((uint32_t)(max_len - s->len) <= 1)
        CALL(String_ThrowLengthError);

    uint32_t new_len = s->len + 1;
    if (CALL(String_Reserve, s, new_len, 0) & 0xff) {
        uint32_t data1 = s->data;
        uint32_t len1 = s->len;
        *(uint8_t *)(data1 + len1) = (uint8_t)param3;

        uint32_t data2 = s->data;
        s->len = new_len;
        *(uint8_t *)(data2 + new_len) = 0;
    }

    uint8_t first_copy = s->first;
    out->first = first_copy;
    out->data = 0;
    out->len = 0;
    out->cap = 0;

    CALL(String_AssignSub, out, s, 0, String_NoPosition);

    uint32_t data = s->data;
    if (data != 0) {
        uint8_t *ref = (uint8_t *)(data - 1);
        uint8_t value = *ref;
        if (value == 0 || value == 0xff) {
            CALL(Mem_Free, ref);
        } else {
            *ref = (uint8_t)(value - 1);
        }
    }

    return param1;
}

/* string assign(const string &other): assigns into the string subobject at this+4, e.g. a Font's text */
GAME_FN(0x544f80, THISCALL, void, String_Assign, (uint8_t *self, String *other)) {
    uint32_t npos = String_NoPosition;
    String *target = (String *)(self + 4);
    uint32_t olen = other->length;
    uint32_t n = olen;
    if (npos < n) n = npos;

    if (target == other) {
        if (target->length < n) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, target);
        uint32_t rest = target->length - n;
        uint32_t keep = npos;
        if (rest < keep) keep = rest;
        if (keep != 0) {
            char *base = target->text + n;
            CALL(Mem_MoveBytes, base, base + keep, rest - keep);
            uint32_t newlen = target->length - keep;
            if ((uint8_t)CALL(String_Reserve, target, newlen, 0)) {
                CALL(String_SetLength, target, newlen);
            }
        }
        CALL(Str_Unshare, target);
        return;
    }

    if (n != 0 && n == olen) {
        uint8_t *shared = (uint8_t *)other->text;
        if (shared == NULL) shared = (uint8_t *)&String_Empty;
        if (shared[-1] < 0xfe) {
            uint8_t *old = (uint8_t *)target->text;
            if (old != NULL) {
                uint8_t c = old[-1];
                if (c == 0 || c == 0xff) {
                    CALL(Mem_Free, old - 1);
                } else {
                    old[-1] = (uint8_t)(c - 1);
                }
            }
            String_Reset(target);
            shared = (uint8_t *)other->text;
            if (shared == NULL) shared = (uint8_t *)&String_Empty;
            target->text = (char *)shared;
            target->length = other->length;
            target->room = other->room;
            uint8_t count = shared[-1];
            shared[-1] = (uint8_t)(count + 1);
            return;
        }
    }

    if ((uint8_t)CALL(String_Reserve, target, n, 1)) {
        const uint8_t *src = (const uint8_t *)other->text;
        if (src == NULL) src = (const uint8_t *)&String_Empty;
        uint8_t *dst = (uint8_t *)target->text;
        for (uint32_t i = 0; i < n; i++) dst[i] = src[i];
        uint8_t *buf = (uint8_t *)target->text;
        target->length = n;
        buf[n] = 0;
    }
}

/* temporary string object as laid out on the stack: allocator byte, then ptr/len/cap */
typedef struct TmpStr {
    uint8_t alloc;      /* 0x00 */
    uint8_t pad[3];
    uint8_t *ptr;       /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
} TmpStr;
_Static_assert(offsetof(TmpStr, ptr) == 4 && offsetof(TmpStr, len) == 8 && offsetof(TmpStr, cap) == 0xc, "TmpStr");

/* formats a printf-style message into a temporary string and assigns it to the string object dest */
GAME_FN(0x5450c0, CDECLCALL, void, String_Format, (uint32_t dest, const char *fmt)) {
    char buf[512];
    TmpStr formatted;

    WIN32(wvsprintfA, buf, fmt, STACK_ARGS(uint32_t, 2));
    formatted.alloc = 0;
    uint32_t n = 0;
    while (buf[n] != '\0') n++;
    formatted.ptr = NULL;
    formatted.len = 0;
    formatted.cap = 0;
    if ((uint8_t)CALL(String_Reserve, &formatted, n, 1) != 0) {
        for (uint32_t i = 0; i < n; i++) formatted.ptr[i] = (uint8_t)buf[i];
        formatted.len = n;
        formatted.ptr[n] = 0;
    }
    CALL(String_Assign, dest, &formatted);
    /* let go of the buffer, the way the string destructor does */
    if (formatted.ptr != NULL) {
        uint8_t users = formatted.ptr[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, formatted.ptr - 1);
        } else {
            formatted.ptr[-1] = (uint8_t)(users - 1);
        }
    }
}

/* sets whether the font draws its text italic */
GAME_FN(0x5451b0, THISCALL, void, Font_SetItalic, (Font *font, uint32_t value)) {
    font->italic = (uint8_t)value;
}

GAME_FN(0x5451c0, THISCALL, void, Font_SetUnderline, (Font *font, uint8_t value)) {
    font->underline = value;
}

GAME_FN(0x5451d0, THISCALL, void, Font_SetStrikeout, (Font *font, uint8_t value)) {
    font->strikeout = value;
}

/* sets the pixel offset the text is drawn at */
GAME_FN(0x5451e0, THISCALL, void, Font_SetOffset, (Font *font, uint32_t x, uint32_t y)) {
    font->offset_x = (int32_t)x;
    font->offset_y = (int32_t)y;
}

/* the string destructor: releases the shared text buffer and clears the fields */
GAME_FN(0x55dc70, THISCALL, void, RefString_Tidy, (String *self)) {
    String_Free(self);
}
