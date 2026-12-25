#include "../decomp.h"

/* conversion flags of one printf specification */
enum {
    FL_PLUS = 0x01,
    FL_SPACE = 0x02,
    FL_LEFT = 0x04,
    FL_ZERO = 0x08,
    FL_LONG = 0x10,
    FL_SHORT = 0x20,
    FL_SIGNED = 0x40,
    FL_ALT = 0x80,
    FL_NEGATIVE = 0x100,
    FL_FORCEOCT = 0x200,
    FL_WIDE = 0x800,
    FL_I64 = 0x8000,
};

/* divides the 64-bit value *hi:*lo by divisor in place, returns the remainder */
static uint32_t DivSmall64(uint32_t *hi, uint32_t *lo, uint32_t divisor) {
    uint32_t r = 0, qh = 0, ql = 0;
    int i;
    for (i = 3; i >= 0; i--) {
        uint32_t w = (i >= 2) ? *hi : *lo;
        uint32_t chunk = (w >> ((i & 1) * 16)) & 0xffff;
        uint32_t cur = (r << 16) | chunk;
        uint32_t q = cur / divisor;
        r = cur % divisor;
        if (i >= 2) qh = (qh << 16) | q; else ql = (ql << 16) | q;
    }
    *hi = qh;
    *lo = ql;
    return r;
}

/* The C library's _output, the core of printf: formats into the stream and returns the characters written. */
GAME_FN(0x5c7c96, CDECLCALL, int32_t, Output_PrintfCore, (uint32_t stream, const uint8_t *fmt, uint32_t *args)) {
    char buf[0x200];
    uint32_t number[2];
    char multibyte[4];
    char prefix[2];
    uint8_t *text = 0;
    int32_t length = 0;
    int32_t written = 0;
    int32_t precision = 0;
    int32_t width = 0, prefix_length = 0, skip = 0, wide_text = 0;
    int32_t hex_offset = 0, capitals = 0, state = 0;
    uint32_t flags = 0;
    int32_t ch;
    int32_t char_class;
    int32_t padding;
    uint32_t lo, hi;
    uint32_t a;

    prefix[0] = 0; prefix[1] = 0;
    ch = (int8_t)*fmt;
    fmt++;
    if (ch == 0) return written;

    for (;;) {
        if (written < 0) return written;
        if (ch < 0x20 || ch > 'x') char_class = 0;
        else char_class = GAME_VAR(uint8_t, ADDR(Crt_CharTypes) + ch) & 0xf;
        state = ((int32_t)(int8_t)GAME_VAR(uint8_t, ADDR(Crt_PrintfStateTable) + char_class * 8 + state)) >> 4;
        if ((uint32_t)state > 7) goto next_char;
        switch (state) {
        case 0:
        put_char:
            wide_text = 0;
            {
                uint8_t *tbl = GAME_VAR(uint8_t *, ADDR(Ctype_Table));
                if (tbl[(uint32_t)(uint8_t)ch * 2 + 1] & 0x80) {
                    CALL(Stream_PutCharCount, (uint32_t)ch, stream, (uint32_t)&written);
                    ch = (int8_t)*fmt;
                    fmt++;
                }
            }
            CALL(Stream_PutCharCount, (uint32_t)ch, stream, (uint32_t)&written);
            goto next_char;
        case 1:
            precision = -1;
            capitals = 0;
            skip = 0;
            width = 0;
            prefix_length = 0;
            flags = 0;
            wide_text = 0;
            goto next_char;
        case 2:
            if (ch == ' ') flags |= FL_SPACE;
            else if (ch == '#') flags |= FL_ALT;
            else if (ch == '+') flags |= FL_PLUS;
            else if (ch == '-') flags |= FL_LEFT;
            else if (ch == '0') flags |= FL_ZERO;
            goto next_char;
        case 3:
            if (ch == '*') {
                width = (int32_t)CALL(Args_GetU32, (uint32_t)&args);
                if (width < 0) {
                    flags |= FL_LEFT;
                    width = -width;
                }
            } else {
                width = ch + width * 10 - '0';
            }
            goto next_char;
        case 4:
            precision = 0;
            goto next_char;
        case 5:
            if (ch == '*') {
                precision = (int32_t)CALL(Args_GetU32, (uint32_t)&args);
                if (precision < 0) precision = -1;
            } else {
                precision = ch + precision * 10 - '0';
            }
            goto next_char;
        case 6:
            if (ch == 'I') {
                if (fmt[0] == '6' && fmt[1] == '4') {
                    fmt += 2;
                    flags |= FL_I64;
                    goto next_char;
                }
                state = 0;
                goto put_char;
            } else if (ch == 'h') {
                flags |= FL_SHORT;
            } else if (ch == 'l') {
                flags |= FL_LONG;
            } else if (ch == 'w') {
                flags |= FL_WIDE;
            }
            goto next_char;
        default:
            break;
        }

        if (ch > 'g') {
            if (ch == 'i') goto signed_number;
            if (ch == 'n') {
                uint32_t p = CALL(Args_GetU32, (uint32_t)&args);
                if (flags & FL_SHORT) *(uint16_t *)p = (uint16_t)written;
                else *(int32_t *)p = written;
                skip = 1;
                goto next_char;
            }
            if (ch == 'o') {
                length = 8;
                if (flags & FL_ALT) flags |= FL_FORCEOCT;
                goto format_number;
            }
            if (ch == 'p') {
                precision = 8;
                goto hex_upper;
            }
            if (ch == 's') goto format_string;
            if (ch == 'u') goto unsigned_number;
            if (ch == 'x') {
                hex_offset = 0x27;
                goto format_hex;
            }
            goto write_output;
        }
        if (ch >= 'e') goto format_float;
        if (ch > 'X') {
            if (ch == 'Z') goto format_object;
            if (ch == 'c') goto format_char;
            if (ch == 'd') goto signed_number;
            goto write_output;
        }
        if (ch == 'X') goto hex_upper;
        if (ch == 'C') goto format_wide_char;
        if (ch == 'E' || ch == 'G') goto upper_float;
        if (ch == 'S') goto format_wide_string;
        goto write_output;

    upper_float:
        capitals = 1;
        ch += 0x20;
    format_float:
        flags |= FL_SIGNED;
        text = (uint8_t *)buf;
        if (precision >= 0) {
            if (precision == 0 && ch == 'g') precision = 1;
        } else {
            precision = 6;
        }
        a = (uint32_t)args;
        args = (uint32_t *)(a + 8);
        number[0] = *(uint32_t *)a;
        number[1] = *(uint32_t *)(a + 4);
        CALL_CDECL(Float_FormatHook, (uint32_t)number, (uint32_t)buf, (uint32_t)ch, (uint32_t)precision, (uint32_t)capitals);
        {
            uint32_t alt = flags & FL_ALT;
            if (alt && precision == 0) {
                CALL_CDECL(Float_ForcePointHook, (uint32_t)buf);
            }
            if (ch == 'g' && alt == 0) {
                CALL_CDECL(Float_CropZerosHook, (uint32_t)buf);
            }
        }
        if (buf[0] == '-') {
            flags |= FL_NEGATIVE;
            text = (uint8_t *)buf + 1;
        }
        length = (int32_t)CALL(Crt_StrLen, (uint32_t)text);
        goto write_output;

    format_wide_char:
        if ((flags & (FL_LONG | FL_SHORT | FL_WIDE)) == 0) flags |= FL_WIDE;
    format_char:
        if (flags & (FL_LONG | FL_WIDE)) {
            uint32_t wc = CALL(Ptr_AdvanceReadPrevWord, (uint32_t)&args);
            length = (int32_t)CALL(CRT_WctombLocked, (uint32_t)buf, wc);
            if (length < 0) skip = 1;
        } else {
            buf[0] = (char)CALL(Args_GetU32, (uint32_t)&args);
            length = 1;
        }
        text = (uint8_t *)buf;
        goto write_output;

    format_object:
        {
            /* %Z takes a counted string: a 16-bit length, then the text at +4 */
            uint32_t p = CALL(Args_GetU32, (uint32_t)&args);
            uint32_t s = 0;
            if (p) s = *(uint32_t *)(p + 4);
            if (p == 0 || s == 0) {
                text = (uint8_t *)Printf_NullText;
                length = (int32_t)CALL(Crt_StrLen, (uint32_t)text);
                goto write_output;
            }
            if (flags & FL_WIDE) {
                length = (int32_t)((uint32_t)(int32_t)*(int16_t *)p >> 1);
                text = (uint8_t *)s;
                wide_text = 1;
                goto write_output;
            }
            wide_text = 0;
            text = (uint8_t *)s;
            length = (int32_t)*(int16_t *)p;
            goto write_output;
        }

    format_wide_string:
        if ((flags & (FL_LONG | FL_SHORT | FL_WIDE)) == 0) flags |= FL_WIDE;
    format_string:
        {
            int32_t lim = precision;
            uint8_t *p, *q;
            if (lim == -1) lim = 0x7fffffff;
            p = (uint8_t *)CALL(Args_GetU32, (uint32_t)&args);
            text = p;
            if (flags & (FL_LONG | FL_WIDE)) {
                if (p == 0) {
                    p = (uint8_t *)Printf_DefaultNullText;
                    text = p;
                }
                wide_text = 1;
                q = p;
                for (;;) {
                    int32_t t = lim;
                    lim--;
                    if (t == 0) break;
                    if (*(uint16_t *)q == 0) break;
                    q += 2;
                }
                length = ((int32_t)((uint32_t)q - (uint32_t)p)) >> 1;
            } else {
                if (p == 0) {
                    p = (uint8_t *)Printf_NullText;
                    text = p;
                }
                q = p;
                for (;;) {
                    int32_t t = lim;
                    lim--;
                    if (t == 0) break;
                    if (*q == 0) break;
                    q++;
                }
                length = (int32_t)((uint32_t)q - (uint32_t)p);
            }
            goto write_output;
        }

    hex_upper:
        hex_offset = 7;
    format_hex:
        length = 0x10;
        if (flags & FL_ALT) {
            prefix[0] = '0';
            prefix[1] = (char)(hex_offset + 0x51);
            prefix_length = 2;
        }
        goto format_number;

    signed_number:
        flags |= FL_SIGNED;
    unsigned_number:
        length = 10;
    format_number:
        if (flags & FL_I64) {
            lo = CALL(Args_GetU64Low, (uint32_t)&args);
            hi = ((uint32_t *)args)[-1];
        } else if (flags & FL_SHORT) {
            uint32_t v = CALL(Args_GetU32, (uint32_t)&args);
            if (flags & FL_SIGNED) {
                lo = (uint32_t)(int32_t)(int16_t)v;
                hi = (uint32_t)((int32_t)lo >> 31);
            } else {
                lo = v & 0xffff;
                hi = 0;
            }
        } else {
            lo = CALL(Args_GetU32, (uint32_t)&args);
            if (flags & FL_SIGNED) hi = (uint32_t)((int32_t)lo >> 31);
            else hi = 0;
        }
        if ((flags & FL_SIGNED) && (int32_t)hi < 0) {
            uint32_t c = (lo != 0);
            lo = (uint32_t)(-(int32_t)lo);
            hi = (uint32_t)(-(int32_t)(hi + c));
            flags |= FL_NEGATIVE;
        }
        if (!(flags & FL_I64)) hi = 0;
        if (precision < 0) precision = 1;
        else flags &= ~(uint32_t)FL_ZERO;
        if ((lo | hi) == 0) prefix_length = 0;
        text = (uint8_t *)buf + 0x1ff;
        for (;;) {
            int32_t t = precision;
            uint32_t rem;
            int32_t dig;
            precision--;
            if (!(t > 0)) {
                if ((lo | hi) == 0) break;
            }
            rem = DivSmall64(&hi, &lo, (uint32_t)length);
            dig = (int32_t)rem + 0x30;
            if (dig > 0x39) dig += hex_offset;
            *text = (uint8_t)dig;
            text--;
        }
        length = (int32_t)((uint32_t)((uint8_t *)buf + 0x1ff) - (uint32_t)text);
        text++;
        if (flags & FL_FORCEOCT) {
            if (*text != '0' || length == 0) {
                text--;
                length++;
                *text = '0';
            }
        }

    write_output:
        if (skip == 0) {
            if (flags & FL_SIGNED) {
                if (flags & FL_NEGATIVE) {
                    prefix[0] = '-';
                    prefix_length = 1;
                } else if (flags & FL_PLUS) {
                    prefix[0] = '+';
                    prefix_length = 1;
                } else if (flags & FL_SPACE) {
                    prefix[0] = ' ';
                    prefix_length = 1;
                }
            }
            padding = width - prefix_length - length;
            if ((flags & (FL_LEFT | FL_ZERO)) == 0) {
                CALL(Stream_PutCharRepeat, ' ', (uint32_t)padding, stream, (uint32_t)&written);
            }
            CALL(Stream_PutChars, (uint32_t)prefix, (uint32_t)prefix_length, stream, (uint32_t)&written);
            if ((flags & FL_ZERO) && !(flags & FL_LEFT)) {
                CALL(Stream_PutCharRepeat, '0', (uint32_t)padding, stream, (uint32_t)&written);
            }
            if (wide_text != 0 && length > 0) {
                int32_t rest = length - 1;
                uint8_t *w = text;
                uint32_t upper = (uint32_t)length & 0xffff0000u;
                for (;;) {
                    uint32_t wc = upper | *(uint16_t *)w;
                    int32_t n;
                    int32_t t;
                    w += 2;
                    n = (int32_t)CALL(CRT_WctombLocked, (uint32_t)multibyte, wc);
                    if (n <= 0) break;
                    CALL(Stream_PutChars, (uint32_t)multibyte, (uint32_t)n, stream, (uint32_t)&written);
                    t = rest;
                    rest--;
                    if (t == 0) break;
                }
            } else {
                CALL(Stream_PutChars, (uint32_t)text, (uint32_t)length, stream, (uint32_t)&written);
            }
            if (flags & FL_LEFT) {
                CALL(Stream_PutCharRepeat, ' ', (uint32_t)padding, stream, (uint32_t)&written);
            }
        }

    next_char:
        ch = (int8_t)*fmt;
        fmt++;
        if (ch == 0) return written;
    }
}
