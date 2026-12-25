/* Scanf core */
#include "../decomp.h"

enum { DIGIT = 4, SPACE = 8, HEX_DIGIT = 0x80, FIRST_HALF = 0x8000 };

typedef struct {
    uint32_t file;
    int taken;            /* characters used up so far, what %n gives */
    int last;             /* the last character read, -1 at the end */
    int has_width, width;
    int digits;
    int8_t skip, big, wide, wide_out;
    uint8_t *out;
    char bytes[2];
    uint16_t character;   /* a byte that isn't valid text gives the previous one again */
} ScanState;

static int read_byte(ScanState *s)
{
    s->taken++;
    return CALL(Stream_GetByte, s->file);
}

static void put_back(ScanState *s, int c)
{
    s->taken--;
    CALL(Stream_PutBackByte, c, s->file);
}

static int has_kind(int c, int kind)
{
    if (GAME_VAR(int, ADDR(Locale_MaxCharBytes)) > 1) return CALL(Char_GetTypeMask, c, kind);
    return GAME_VAR(uint8_t *, ADDR(Ctype_Table))[c * 2] & kind;
}

static int is_first_half(int c)
{
    return GAME_VAR(uint8_t *, ADDR(Ctype_Table))[(uint8_t)c * 2 + 1] & FIRST_HALF >> 8;
}

/* a sign in front of a number; answers whether that used up the whole width */
static int read_sign(ScanState *s, int *negative)
{
    if (s->last == '-') *negative = 1;
    else if (s->last != '+') return 0;
    if (--s->width == 0 && s->has_width) return 1;
    s->last = read_byte(s);
    return 0;
}

static char *read_digits(ScanState *s, char *p)
{
    while (has_kind(s->last, DIGIT) && s->width--) {
        s->digits++;
        *p++ = s->last;
        s->last = read_byte(s);
    }
    return p;
}

/* %e %f %g: collects the text of the number, the library's own atof does the rest */
static void collect_float(ScanState *s, char *text)
{
    char *p = text;
    if (s->last == '-') *p++ = '-';
    if (s->last == '-' || s->last == '+') {
        s->width--;
        s->last = read_byte(s);
    }
    if (!s->has_width || s->width > 349) s->width = 349;
    p = read_digits(s, p);
    if (GAME_VAR(char, ADDR(Locale_DecimalPoint)) == (char)s->last && s->width--) {
        s->last = read_byte(s);
        *p++ = GAME_VAR(char, ADDR(Locale_DecimalPoint));
        p = read_digits(s, p);
    }
    if (s->digits && (s->last == 'e' || s->last == 'E') && s->width--) {
        *p++ = 'e';
        s->last = read_byte(s);
        if (s->last == '-') *p++ = '-';
        if (s->last == '-' || s->last == '+') {
            if (s->width--) s->last = read_byte(s);
            else s->width = 0;
        }
        p = read_digits(s, p);
    }
    put_back(s, s->last);
    *p = 0;
}

static int64_t read_number(ScanState *s, int base, int is64)
{
    int64_t value = 0;
    for (;;) {
        if (!has_kind(s->last, base == 16 ? HEX_DIGIT : DIGIT) || (base == 8 && s->last >= '8')) {
            put_back(s, s->last);
            return value;
        }
        if (base == 16) s->last = CALL(HexDigit_Adjust, s->last);
        value = (is64 ? value : (uint32_t)value) * base + (s->last - '0');
        s->digits++;
        if (s->has_width && --s->width == 0) return value;
        s->last = read_byte(s);
    }
}

/* %c %s %[: reads while the characters are in the set (or not in it, for unwanted = 0xff).
 * Answers where the set ends, 0 if it never does or nothing fits */
static const uint8_t *read_set(ScanState *s, char kind, const uint8_t *set, uint8_t unwanted)
{
    uint8_t in_set[32], previous = 0;
    CALL(Crt_MemSet, in_set, 0, 32);
    if (kind == '{' && *set == ']') {
        previous = *set++;
        in_set[']' >> 3] = 1 << (']' & 7);
    }
    while (*set != ']') {
        uint8_t c = *set++;
        if (c != '-' || !previous || *set == ']') {
            in_set[c >> 3] |= 1 << (c & 7);
            previous = c;
        } else {
            uint8_t low = previous, high = *set++;
            if (low >= high) low = high, high = previous;
            for (int i = low; i <= high; i++) in_set[i >> 3] |= 1 << (i & 7);
            previous = 0;
        }
    }
    if (!*set) return 0;

    int got = 0;
    put_back(s, s->last);
    while (!s->has_width || s->width--) {
        int c = s->last = read_byte(s);
        if (c == -1 || !((in_set[c >> 3] ^ unwanted) & 1 << (c & 7))) {
            put_back(s, c);
            break;
        }
        got = 1;
        if (s->skip) continue;
        if (s->wide_out) {
            s->bytes[0] = c;
            if (is_first_half(c)) s->bytes[1] = read_byte(s);
            CALL(Char_ConvertToWideSafe, &s->character, s->bytes, GAME_VAR(int, ADDR(Locale_MaxCharBytes)));
            *(uint16_t *)s->out = s->character;
            s->out += 2;
        } else {
            *s->out++ = c;
        }
    }
    return got ? set : 0;
}

/* the C library's _input, what sscanf does its work with */
GAME_FN(0x5cbb67, CDECLCALL, int, Scan_Input, (uint32_t file, const uint8_t *format, uint32_t *args)) {
    ScanState s = { .file = file };
    int stored = 0;
    int8_t matched = 0;

    while (*format) {
        if (has_kind(*format, SPACE)) {
            s.taken--;
            CALL(Stream_PutBackByte, CALL(Scan_SkipWhitespace, &s.taken, file), file);
            while (CALL(Flags_HasBit8, *++format));
        }
        if (*format != '%') {
            s.last = read_byte(&s);
            if (*format++ != s.last) {
                put_back(&s, s.last);
                break;
            }
            if (is_first_half(s.last)) {
                int second = read_byte(&s);
                if (*format++ != second) {
                    put_back(&s, second);
                    put_back(&s, s.last);
                    break;
                }
                s.taken--;
            }
        } else {
            int is64 = 0, done = 0;
            s.has_width = s.width = s.digits = s.skip = s.wide = s.wide_out = 0;
            s.big = 1;
            while (!done) {
                int c = *++format;
                if (has_kind(c, DIGIT)) {
                    s.has_width++;
                    s.width = s.width * 10 + c - '0';
                } else if (c == '*') s.skip++;
                else if (c == 'h') { s.big--; s.wide--; }
                else if (c == 'l') { s.big++; s.wide++; }
                else if (c == 'L') s.big++;
                else if (c == 'w') s.wide++;
                else if (c == 'I' && format[1] == '6' && format[2] == '4') { is64++; format += 2; }
                else if (c != 'F' && c != 'N') done = 1;
            }
            uint32_t *arg = args;
            if (!s.skip) s.out = (uint8_t *)*args++;
            if (!s.wide) s.wide = *format == 'S' || *format == 'C' ? 1 : -1;

            char kind = *format | 0x20;   /* this also makes [ into { */
            if (kind == 'c' || kind == '{') s.last = read_byte(&s);
            else if (kind != 'n') s.last = CALL(Scan_SkipWhitespace, &s.taken, file);
            if (s.has_width && !s.width) {
                put_back(&s, s.last);
                break;
            }

            const uint8_t *set = 0;
            int base = 10, negative = 0;
            int64_t value = 0;
            switch (kind) {
            case 'c':
                if (!s.has_width) { s.width++; s.has_width = 1; }
                s.wide_out = s.wide > 0;
                if (!read_set(&s, kind, (uint8_t *)ADDR(Scanf_SetBuffer), 0xff)) goto end;
                if (!s.skip) stored++;
                break;
            case 's':
            case '{':
                s.wide_out = s.wide > 0;
                if (kind == 's') {
                    if (!read_set(&s, kind, (const uint8_t *)STR(0x5f1ebc, " \t-\r]"), 0xff)) goto end;
                } else {
                    set = ++format;
                    set = *set == '^' ? read_set(&s, kind, set + 1, 0xff) : read_set(&s, kind, set, 0);
                    if (!set) goto end;
                    format = set;
                }
                if (s.skip) break;
                stored++;
                if (s.wide_out) *(uint16_t *)s.out = 0;
                else *s.out = 0;
                break;
            case 'e':
            case 'f':
            case 'g': {
                char text[352];
                collect_float(&s, text);
                if (!s.digits) goto end;
                if (s.skip) break;
                stored++;
                CALL_CDECL(Float_AssignHook, s.big - 1, s.out, text);
                break;
            }
            case 'i':
            case 'x':
                done = read_sign(&s, &negative);
                if (kind == 'x') base = 16;
                if (s.last == '0') {
                    s.last = read_byte(&s);
                    if ((char)s.last == 'x' || (char)s.last == 'X') {
                        s.last = read_byte(&s);
                        base = 16;
                    } else {
                        s.digits = 1;
                        if (kind == 'x') {
                            put_back(&s, s.last);
                            s.last = '0';
                        } else {
                            base = 8;
                        }
                    }
                }
                goto number;
            case 'p':
                s.big = 1;
                if (!is64) base = 16;
            case 'd':
            case 'o':
            case 'u':
                if (kind == 'o') base = 8;
                done = read_sign(&s, &negative);
            number:
                if (!done) value = read_number(&s, base, is64);
                if (negative) value = -value;
                if (!s.digits) goto end;
                if (s.skip) break;
                stored++;
                goto store;
            case 'n':
                value = s.taken;
                if (s.skip) break;
                if (is64) value = 0;
            store:
                if (is64) *(int64_t *)s.out = value;
                else if (s.big) *(uint32_t *)s.out = value;
                else *(uint16_t *)s.out = value;
                break;
            default:
                if (*format != s.last) {
                    put_back(&s, s.last);
                    goto end;
                }
                matched--;
                if (!s.skip) args = arg;
            }
            matched++;
            format++;
        }
        if (s.last == -1 && !(format[0] == '%' && format[1] == 'n')) break;
    }
end:
    return s.last == -1 && !stored && !matched ? -1 : stored;
}

/* clears bit 0x20 and subtracts 7 unless the character is a hex digit */
GAME_FN(0x5cc58c, CDECLCALL, uint32_t, HexDigit_Adjust, (uint32_t ch)) {
    uint32_t flags;
    if (Locale_MaxCharBytes > 1)
        flags = CALL(Char_GetTypeMask, ch, 4);
    else
        flags = GAME_VAR(uint8_t *, ADDR(Ctype_Table))[ch * 2] & 4;

    if (flags == 0)
        ch = (ch & 0xffffffdf) - 7;
    return ch;
}

/* reads the next byte from a FILE, refilling the buffer when it runs out */
GAME_FN(0x5cc5c3, CDECLCALL, uint32_t, Stream_GetByte, (uint32_t *fp)) {
    uint32_t count = FIELD(uint32_t, fp, 0x04) - 1;
    FIELD(uint32_t, fp, 0x04) = count;
    if ((int32_t)count < 0)
        return CALL(Crt_Filbuf, fp);

    uint32_t p = FIELD(uint32_t, fp, 0x00);
    uint32_t b = *(uint8_t *)p;
    FIELD(uint32_t, fp, 0x00) = p + 1;
    return b;
}

/* pushes a byte back onto a stream, unless there is nothing to push back */
GAME_FN(0x5cc5dd, CDECLCALL, void, Stream_PutBackByte, (uint32_t ch, uint32_t *fp)) {
    if (ch != 0xffffffff)
        CALL(Stream_PutChar, ch, fp);
}

/* advances a counter while skipping whitespace characters on a stream */
GAME_FN(0x5cc5f4, CDECLCALL, uint32_t, Scan_SkipWhitespace, (uint32_t *count, uint32_t *fp)) {
    uint32_t ch;
    do {
        ++*count;
        ch = CALL(Stream_GetByte, fp);
    } while (CALL(Flags_HasBit8, ch));
    return ch;
}
