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
} Scan_5cbb67;

static int read_5cbb67(Scan_5cbb67 *s)
{
    s->taken++;
    return CALL(Stream_GetByte, s->file);
}

static void put_back_5cbb67(Scan_5cbb67 *s, int c)
{
    s->taken--;
    CALL(Stream_PutBackByte, c, s->file);
}

static int is_5cbb67(int c, int kind)
{
    if (GAME_VAR(int, ADDR(Locale_MaxCharBytes)) > 1) return CALL(Char_GetTypeMask, c, kind);
    return GAME_VAR(uint8_t *, ADDR(Ctype_Table))[c * 2] & kind;
}

static int is_first_half_5cbb67(int c)
{
    return GAME_VAR(uint8_t *, ADDR(Ctype_Table))[(uint8_t)c * 2 + 1] & FIRST_HALF >> 8;
}

/* a sign in front of a number; answers whether that used up the whole width */
static int sign_5cbb67(Scan_5cbb67 *s, int *negative)
{
    if (s->last == '-') *negative = 1;
    else if (s->last != '+') return 0;
    if (--s->width == 0 && s->has_width) return 1;
    s->last = read_5cbb67(s);
    return 0;
}

static char *digits_5cbb67(Scan_5cbb67 *s, char *p)
{
    while (is_5cbb67(s->last, DIGIT) && s->width--) {
        s->digits++;
        *p++ = s->last;
        s->last = read_5cbb67(s);
    }
    return p;
}

/* %e %f %g: collects the text of the number, the library's own atof does the rest */
static void float_5cbb67(Scan_5cbb67 *s, char *text)
{
    char *p = text;
    if (s->last == '-') *p++ = '-';
    if (s->last == '-' || s->last == '+') {
        s->width--;
        s->last = read_5cbb67(s);
    }
    if (!s->has_width || s->width > 349) s->width = 349;
    p = digits_5cbb67(s, p);
    if (GAME_VAR(char, ADDR(Locale_DecimalPoint)) == (char)s->last && s->width--) {
        s->last = read_5cbb67(s);
        *p++ = GAME_VAR(char, ADDR(Locale_DecimalPoint));
        p = digits_5cbb67(s, p);
    }
    if (s->digits && (s->last == 'e' || s->last == 'E') && s->width--) {
        *p++ = 'e';
        s->last = read_5cbb67(s);
        if (s->last == '-') *p++ = '-';
        if (s->last == '-' || s->last == '+') {
            if (s->width--) s->last = read_5cbb67(s);
            else s->width = 0;
        }
        p = digits_5cbb67(s, p);
    }
    put_back_5cbb67(s, s->last);
    *p = 0;
}

static int64_t number_5cbb67(Scan_5cbb67 *s, int base, int is64)
{
    int64_t value = 0;
    for (;;) {
        if (!is_5cbb67(s->last, base == 16 ? HEX_DIGIT : DIGIT) || (base == 8 && s->last >= '8')) {
            put_back_5cbb67(s, s->last);
            return value;
        }
        if (base == 16) s->last = CALL(HexDigit_Adjust, s->last);
        value = (is64 ? value : (uint32_t)value) * base + (s->last - '0');
        s->digits++;
        if (s->has_width && --s->width == 0) return value;
        s->last = read_5cbb67(s);
    }
}

/* %c %s %[: reads while the characters are in the set (or not in it, for unwanted = 0xff).
 * Answers where the set ends, 0 if it never does or nothing fits */
static const uint8_t *text_5cbb67(Scan_5cbb67 *s, char kind, const uint8_t *set, uint8_t unwanted)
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
    put_back_5cbb67(s, s->last);
    while (!s->has_width || s->width--) {
        int c = s->last = read_5cbb67(s);
        if (c == -1 || !((in_set[c >> 3] ^ unwanted) & 1 << (c & 7))) {
            put_back_5cbb67(s, c);
            break;
        }
        got = 1;
        if (s->skip) continue;
        if (s->wide_out) {
            s->bytes[0] = c;
            if (is_first_half_5cbb67(c)) s->bytes[1] = read_5cbb67(s);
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
    Scan_5cbb67 s = { .file = file };
    int stored = 0;
    int8_t matched = 0;

    while (*format) {
        if (is_5cbb67(*format, SPACE)) {
            s.taken--;
            CALL(Stream_PutBackByte, CALL(Scan_SkipWhitespace, &s.taken, file), file);
            while (CALL(Flags_HasBit8, *++format));
        }
        if (*format != '%') {
            s.last = read_5cbb67(&s);
            if (*format++ != s.last) {
                put_back_5cbb67(&s, s.last);
                break;
            }
            if (is_first_half_5cbb67(s.last)) {
                int second = read_5cbb67(&s);
                if (*format++ != second) {
                    put_back_5cbb67(&s, second);
                    put_back_5cbb67(&s, s.last);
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
                if (is_5cbb67(c, DIGIT)) {
                    s.has_width++;
                    s.width = s.width * 10 + c - '0';
                } else if (c == '*') s.skip++;
                else if (c == 'h') s.big--, s.wide--;
                else if (c == 'l') s.big++, s.wide++;
                else if (c == 'L') s.big++;
                else if (c == 'w') s.wide++;
                else if (c == 'I' && format[1] == '6' && format[2] == '4') is64++, format += 2;
                else if (c != 'F' && c != 'N') done = 1;
            }
            uint32_t *arg = args;
            if (!s.skip) s.out = (uint8_t *)*args++;
            if (!s.wide) s.wide = *format == 'S' || *format == 'C' ? 1 : -1;

            char kind = *format | 0x20;   /* this also makes [ into { */
            if (kind == 'c' || kind == '{') s.last = read_5cbb67(&s);
            else if (kind != 'n') s.last = CALL(Scan_SkipWhitespace, &s.taken, file);
            if (s.has_width && !s.width) {
                put_back_5cbb67(&s, s.last);
                break;
            }

            const uint8_t *set = 0;
            int base = 10, negative = 0;
            int64_t value = 0;
            switch (kind) {
            case 'c':
                if (!s.has_width) s.width++, s.has_width = 1;
                s.wide_out = s.wide > 0;
                if (!text_5cbb67(&s, kind, (uint8_t *)0x5f1ec4, 0xff)) goto end;
                if (!s.skip) stored++;
                break;
            case 's':
            case '{':
                s.wide_out = s.wide > 0;
                if (kind == 's') {
                    if (!text_5cbb67(&s, kind, (uint8_t *)STR(0x5f1ebc, " \t-\r]"), 0xff)) goto end;
                } else {
                    set = ++format;
                    set = *set == '^' ? text_5cbb67(&s, kind, set + 1, 0xff) : text_5cbb67(&s, kind, set, 0);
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
                float_5cbb67(&s, text);
                if (!s.digits) goto end;
                if (s.skip) break;
                stored++;
                CALL_CDECL(Float_AssignHook, s.big - 1, s.out, text);
                break;
            }
            case 'i':
            case 'x':
                done = sign_5cbb67(&s, &negative);
                if (kind == 'x') base = 16;
                if (s.last == '0') {
                    s.last = read_5cbb67(&s);
                    if ((char)s.last == 'x' || (char)s.last == 'X') {
                        s.last = read_5cbb67(&s);
                        base = 16;
                    } else {
                        s.digits = 1;
                        if (kind == 'x') {
                            put_back_5cbb67(&s, s.last);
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
                done = sign_5cbb67(&s, &negative);
            number:
                if (!done) value = number_5cbb67(&s, base, is64);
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
                    put_back_5cbb67(&s, s.last);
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
