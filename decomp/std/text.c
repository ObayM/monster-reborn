/* Small helpers for text, memory and numbers */
#include "../types/std.h"

/* random number in [0, n): uses rand()%n when Duel_GetVersion() < 1000, otherwise rand()*n/0x7fff */
GAME_FN(0x5bddb0, CDECLCALL, int32_t, Rand_Range, (int32_t n)) {
    if ((int32_t)CALL(Duel_GetVersion) < 1000) {
        int32_t r = (int32_t)CALL(Rand_Next);
        return r % n;
    }
    int32_t r = (int32_t)CALL(Rand_Next);
    return (int32_t)((uint32_t)r * (uint32_t)n) / 0x7fff;
}

GAME_FN(0x5bddf0, CDECLCALL, void, MemZero, (void *dest, uint32_t size)) {
    uint32_t *dwords = (uint32_t *)dest;
    for (uint32_t count = size >> 2; count != 0; count--) {
        *dwords++ = 0;
    }
    uint8_t *bytes = (uint8_t *)dwords;
    for (uint32_t count = size & 3; count != 0; count--) {
        *bytes++ = 0;
    }
}

GAME_FN(0x5bde10, CDECLCALL, uint32_t, MemCopy, (uint32_t *dst, uint32_t *src, uint32_t size)) {
    uint32_t count = size >> 2;
    while (count != 0) {
        *dst++ = *src++;
        count--;
    }
    uint8_t *bytes_dst = (uint8_t *)dst;
    uint8_t *bytes_src = (uint8_t *)src;
    count = size & 3;
    while (count != 0) {
        *bytes_dst++ = *bytes_src++;
        count--;
    }
    return size;
}

/* copies a string, returns its length including the terminator. Small numbers name a dialog's text */
GAME_FN(0x5bde30, CDECLCALL, uint32_t, Text_Copy, (char *dst, char *src)) {
    uint32_t s = (uint32_t)src;
    if ((s & 0xfffe0000u) == 0) {
        s = CALL(Dialog_Text, s);
    }

    uint32_t length = 0;
    while (((const volatile uint8_t *)s)[length] != 0) {
        length++;
    }
    length++;

    uint32_t dwords = length >> 2;
    uint32_t offset = dwords << 2;
    const volatile uint8_t *from = (const volatile uint8_t *)s;

    for (uint32_t i = 0; i < dwords; i++) {
        ((volatile uint32_t *)dst)[i] = ((const volatile uint32_t *)s)[i];
    }
    for (uint32_t i = 0; i < (length & 3); i++) {
        ((volatile uint8_t *)dst)[offset + i] = from[offset + i];
    }

    return length;
}

/* appends a string at the end of another. Small numbers name a dialog's text */
GAME_FN(0x5bde70, CDECLCALL, uint32_t, Text_Append, (uint32_t dst, uint32_t src)) {
    uint32_t s = src;
    if ((s & 0xfffe0000u) == 0) {
        s = CALL(Dialog_Text, s);
    }

    uint8_t *from = (uint8_t *)s;
    uint32_t count = 0;
    while (*from != 0) {
        ++from;
        ++count;
    }
    ++count;

    uint8_t *to = (uint8_t *)dst;
    while (*to != 0) {
        ++to;
    }

    from = (uint8_t *)s;
    uint32_t dwords = count >> 2;
    for (uint32_t i = 0; i < dwords; ++i) {
        uint32_t word = FIELD(uint32_t, from, 0);
        FIELD(uint32_t, to, 0) = word;
        from += 4;
        to += 4;
    }

    uint32_t bytes = count & 3;
    for (uint32_t i = 0; i < bytes; ++i) {
        *to++ = *from++;
    }

    return 0;
}

/* appends a number as decimal digits, using the caller's frame as scratch space */
GAME_FN(0x5bdec0, CDECLCALL, uint32_t, Text_AppendNumber, (uint32_t dst, int32_t value)) {
    uint8_t *buf = (uint8_t *)guest_frame() + 0x08;
    int32_t pos = 15;
    int32_t rest = value;
    buf[15] = 0;
    do {
        int32_t digit = rest % 10;
        pos--;
        buf[pos] = (uint8_t)(digit + 0x30);
        rest = rest / 10;
    } while (rest != 0);
    return CALL(Text_Append, dst, (uint32_t)(buf + pos));
}

/* forwards two arguments to Text_AppendNumber and returns its result */
GAME_FN(0x5bdf20, CDECLCALL, uint32_t, Text_AppendDecimal, (uint32_t dst, uint32_t value)) {
    return CALL(Text_AppendNumber, dst, value);
}

/* formats a string, expanding a "%s" placeholder with another string. Small numbers name a dialog's text */
GAME_FN(0x5bdf40, CDECLCALL, void, Format_ExpandString, (char *dst, uint32_t fmt, uint32_t arg)) {
    uint32_t s = fmt;
    dst[0] = '\0';
    if ((s & 0xfffe0000u) == 0) {
        s = CALL(Dialog_Text, s);
    }
    uint32_t a = arg;
    if ((a & 0xfffe0000u) == 0) {
        a = CALL(Dialog_Text, a);
    }
    if (s != 0) {
        char c = *(char *)s;
        while (c != '\0') {
            if (c == '%' && *(char *)(s + 1) == 's') {
                dst[0] = '\0';
                CALL(Text_Append, dst, a);
                CALL(Text_Append, dst, s + 2);
                return;
            }
            dst[0] = c;
            dst++;
            s++;
            c = *(char *)s;
        }
        dst[0] = '\0';
    }
}

/* copies a string up to the first "%d", substituting the value and appending the remaining text */
GAME_FN(0x5bdfc0, CDECLCALL, void, Format_PercentD, (uint8_t *dst, uint32_t src, uint32_t value)) {
    *dst = 0;

    if ((src & 0xfffe0000u) == 0) {
        src = CALL(Dialog_Text, src);
    }

    uint8_t *s = (uint8_t *)src;
    uint8_t c = *s;
    while (c != 0) {
        if (c == '%' && s[1] == 'd') {
            break;
        }
        *dst = c;
        dst++;
        s++;
        c = *s;
    }
    *dst = 0;

    if (c == 0) {
        return;
    }

    s += 2;

    if (CALL(Language_IsJapanese) != 0) {
        CALL(Text_AppendDecimal, dst, value);
    } else {
        CALL(Text_AppendNumber, dst, value);
    }

    CALL(Text_Append, dst, s);
}

GAME_FN(0x5be050, CDECLCALL, int32_t, Half_RoundUp, (int32_t x)) {
    int32_t doubled = (int32_t)((uint32_t)x * 5u + 5u);
    return doubled / 10;
}

GAME_FN(0x5be070, CDECLCALL, int32_t, Half_RoundDown, (int32_t x)) {
    int32_t doubled = (int32_t)((uint32_t)x * 5u + 4u);
    return doubled / 10;
}

GAME_FN(0x5be130, CDECLCALL, uint16_t, Language_Get, (void)) {
    return Language_Current;
}

GAME_FN(0x5be140, CDECLCALL, void, Language_Set, (int16_t language)) {
    Language_Current = language;
}

/* returns 1 when the word at Language_Current is zero */
GAME_FN(0x5be150, CDECLCALL, uint32_t, Language_IsJapanese, (void)) {
    return (uint32_t)(Language_Current == 0);
}

/* forward copy matching rep movsd followed by rep movsb */
static void copy_forward(uint8_t *dst, const uint8_t *src, uint32_t count) {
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

static uint32_t text_length(const uint8_t *text) {
    volatile const uint8_t *p = text;
    uint32_t n = 0;
    while (p[n] != 0)
        n++;
    return n;
}

/* std::string::replace: erases erase_count characters at pos and inserts insert_count bytes from src */
GAME_FN(0x5bfcf0, THISCALL, uint32_t, String_Replace,
        (String *self, uint32_t pos, uint32_t erase_count, const uint8_t *src, uint32_t insert_count)) {
    if (self->length < pos)
        CALL(String_ThrowOutOfRange);

    uint32_t cur_length = self->length;
    uint32_t removable = cur_length - pos;
    if (removable < erase_count) {
        erase_count = removable;
        *(uint32_t *)((uint8_t *)guest_frame() + 0x1c) = erase_count;
    }

    if (String_NoPosition - insert_count <= cur_length - erase_count)
        CALL(String_ThrowLengthError);

    /* the buffer is shared with other strings: make a private copy of the old text first */
    uint8_t *old_text = (uint8_t *)self->text;
    if (old_text != NULL && old_text[-1] != 0 && old_text[-1] != 0xFF) {
        CALL(String_Tidy, self, 1);
        uint32_t old_length = text_length(old_text);
        if ((CALL(String_Reserve, self, old_length, 1) & 0xFF) != 0) {
            if (old_length != 0)
                copy_forward((uint8_t *)self->text, old_text, old_length);
            uint8_t *new_text = (uint8_t *)self->text;
            self->length = old_length;
            new_text[old_length] = 0;
        }
    }

    uint32_t tail_length = self->length - pos - erase_count;
    if (insert_count < erase_count) {
        uint8_t *base = (uint8_t *)self->text + pos;
        CALL(Mem_MoveBytes, base + insert_count, base + erase_count, tail_length);
    }

    if (insert_count == 0 && erase_count == 0)
        return (uint32_t)self;

    uint32_t new_length = (insert_count - erase_count) + self->length;
    if (new_length > 0xFFFFFFFD)
        CALL(String_ThrowLengthError);

    uint8_t *text = (uint8_t *)self->text;
    if (text != NULL && text[-1] != 0 && text[-1] != 0xFF) {
        if (new_length == 0) {
            text[-1]--;
            CALL(String_Tidy, self, 0);
            return (uint32_t)self;
        }
        CALL(String_Grow, self, new_length);
    } else {
        if (new_length == 0) {
            if (text == NULL)
                return (uint32_t)self;
            self->length = 0;
            *text = 0;
            return (uint32_t)self;
        }
        if (self->room < new_length)
            CALL(String_Grow, self, new_length);
    }

    if (erase_count < insert_count) {
        uint8_t *base = (uint8_t *)self->text + pos;
        CALL(Mem_MoveBytes, base + insert_count, base + erase_count, tail_length);
    }

    if (insert_count != 0)
        copy_forward((uint8_t *)self->text + pos, src, insert_count);

    uint8_t *final_text = (uint8_t *)self->text;
    self->length = new_length;
    final_text[new_length] = 0;

    return (uint32_t)self;
}
