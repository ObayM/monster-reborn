#include "../decomp.h"

/* printf core (_output): formats fmt with args into stream via the CRT output helpers, returns chars written */
static uint32_t DivSmall64_5c7c96(uint32_t *hi, uint32_t *lo, uint32_t d) {
    uint32_t r = 0, qh = 0, ql = 0;
    int i;
    for (i = 3; i >= 0; i--) {
        uint32_t w = (i >= 2) ? *hi : *lo;
        uint32_t chunk = (w >> ((i & 1) * 16)) & 0xffff;
        uint32_t cur = (r << 16) | chunk;
        uint32_t q = cur / d;
        r = cur % d;
        if (i >= 2) qh = (qh << 16) | q; else ql = (ql << 16) | q;
    }
    *hi = qh;
    *lo = ql;
    return r;
}

GAME_FN(0x5c7c96, CDECLCALL, int32_t, Output_PrintfCore, (uint32_t stream, const uint8_t *fmt, uint32_t *args)) {
    char buf[0x200];
    uint32_t dbl[2];
    char mbbuf[4];
    char prefix[2];
    uint8_t *text = 0;
    int32_t textlen = 0;
    int32_t charsout = 0;
    int32_t precision = 0;
    int32_t fldwidth = 0, prefixlen = 0, no_output = 0, bufwide = 0;
    int32_t hexadd = 0, capexp = 0, state = 0;
    uint32_t flags = 0;
    int32_t ch;
    int32_t cls;
    int32_t pad;
    uint32_t lo, hi;
    uint32_t a;

    prefix[0] = 0; prefix[1] = 0;
    ch = (int8_t)*fmt;
    fmt++;
    if (ch == 0) return charsout;

    for (;;) {
        if (charsout < 0) return charsout;
        if (ch < 0x20 || ch > 0x78) cls = 0;
        else cls = GAME_VAR(uint8_t, ADDR(Crt_CharTypes) + ch) & 0xf;
        state = ((int32_t)(int8_t)GAME_VAR(uint8_t, ADDR(Crt_PrintfStateTable) + cls * 8 + state)) >> 4;
        if ((uint32_t)state > 7) goto next_char;
        switch (state) {
        case 0:
        L_normal:
            bufwide = 0;
            {
                uint8_t *tbl = GAME_VAR(uint8_t *, ADDR(Ctype_Table));
                if (tbl[(uint32_t)(uint8_t)ch * 2 + 1] & 0x80) {
                    CALL(Stream_PutCharCount, (uint32_t)ch, stream, (uint32_t)&charsout);
                    ch = (int8_t)*fmt;
                    fmt++;
                }
            }
            CALL(Stream_PutCharCount, (uint32_t)ch, stream, (uint32_t)&charsout);
            goto next_char;
        case 1:
            precision = -1;
            capexp = 0;
            no_output = 0;
            fldwidth = 0;
            prefixlen = 0;
            flags = 0;
            bufwide = 0;
            goto next_char;
        case 2:
            if (ch == 0x20) flags |= 2;
            else if (ch == 0x23) flags |= 0x80;
            else if (ch == 0x2b) flags |= 1;
            else if (ch == 0x2d) flags |= 4;
            else if (ch == 0x30) flags |= 8;
            goto next_char;
        case 3:
            if (ch == 0x2a) {
                fldwidth = (int32_t)CALL(Args_GetU32, (uint32_t)&args);
                if (fldwidth < 0) {
                    flags |= 4;
                    fldwidth = -fldwidth;
                }
            } else {
                fldwidth = ch + fldwidth * 10 - 0x30;
            }
            goto next_char;
        case 4:
            precision = 0;
            goto next_char;
        case 5:
            if (ch == 0x2a) {
                precision = (int32_t)CALL(Args_GetU32, (uint32_t)&args);
                if (precision < 0) precision = -1;
            } else {
                precision = ch + precision * 10 - 0x30;
            }
            goto next_char;
        case 6:
            if (ch == 0x49) {
                if (fmt[0] == 0x36 && fmt[1] == 0x34) {
                    fmt += 2;
                    flags |= 0x8000;
                    goto next_char;
                }
                state = 0;
                goto L_normal;
            } else if (ch == 0x68) {
                flags |= 0x20;
            } else if (ch == 0x6c) {
                flags |= 0x10;
            } else if (ch == 0x77) {
                flags |= 0x800;
            }
            goto next_char;
        default:
            break;
        }

        if (ch > 0x67) {
            if (ch == 0x69) goto L_817b;
            if (ch == 0x6e) {
                uint32_t p = CALL(Args_GetU32, (uint32_t)&args);
                if (flags & 0x20) *(uint16_t *)p = (uint16_t)charsout;
                else *(int32_t *)p = charsout;
                no_output = 1;
                goto next_char;
            }
            if (ch == 0x6f) {
                textlen = 8;
                if (flags & 0x80) flags |= 0x200;
                goto L_8186;
            }
            if (ch == 0x70) {
                precision = 8;
                goto L_8115;
            }
            if (ch == 0x73) goto L_7ec3;
            if (ch == 0x75) goto L_817f;
            if (ch == 0x78) {
                hexadd = 0x27;
                goto L_811c;
            }
            goto L_82a0;
        }
        if (ch >= 0x65) goto L_7f24;
        if (ch > 0x58) {
            if (ch == 0x5a) goto L_7fb9;
            if (ch == 0x63) goto L_7f51;
            if (ch == 0x64) goto L_817b;
            goto L_82a0;
        }
        if (ch == 0x58) goto L_8115;
        if (ch == 0x43) goto L_7f45;
        if (ch == 0x45 || ch == 0x47) goto L_7f1a;
        if (ch == 0x53) goto L_7eb7;
        goto L_82a0;

    L_7f1a:
        capexp = 1;
        ch += 0x20;
    L_7f24:
        flags |= 0x40;
        text = (uint8_t *)buf;
        if (precision >= 0) {
            if (precision == 0 && ch == 0x67) precision = 1;
        } else {
            precision = 6;
        }
        a = (uint32_t)args;
        args = (uint32_t *)(a + 8);
        dbl[0] = *(uint32_t *)a;
        dbl[1] = *(uint32_t *)(a + 4);
        CALL_CDECL(Float_FormatHook, (uint32_t)dbl, (uint32_t)buf, (uint32_t)ch, (uint32_t)precision, (uint32_t)capexp);
        {
            uint32_t alt = flags & 0x80;
            if (alt && precision == 0) {
                CALL_CDECL(Float_ForcePointHook, (uint32_t)buf);
            }
            if (ch == 0x67 && alt == 0) {
                CALL_CDECL(Float_CropZerosHook, (uint32_t)buf);
            }
        }
        if (buf[0] == 0x2d) {
            flags |= 0x100;
            text = (uint8_t *)buf + 1;
        }
        textlen = (int32_t)CALL(Crt_StrLen, (uint32_t)text);
        goto L_82a0;

    L_7f45:
        if ((flags & 0x830) == 0) flags |= 0x800;
    L_7f51:
        if (flags & 0x810) {
            uint32_t wc = CALL(Ptr_AdvanceReadPrevWord, (uint32_t)&args);
            textlen = (int32_t)CALL(CRT_WctombLocked, (uint32_t)buf, wc);
            if (textlen < 0) no_output = 1;
        } else {
            buf[0] = (char)CALL(Args_GetU32, (uint32_t)&args);
            textlen = 1;
        }
        text = (uint8_t *)buf;
        goto L_82a0;

    L_7fb9:
        {
            uint32_t p = CALL(Args_GetU32, (uint32_t)&args);
            uint32_t s = 0;
            if (p) s = *(uint32_t *)(p + 4);
            if (p == 0 || s == 0) {
                text = GAME_VAR(uint8_t *, ADDR(Printf_NullText));
                textlen = (int32_t)CALL(Crt_StrLen, (uint32_t)text);
                goto L_82a0;
            }
            if (flags & 0x800) {
                textlen = (int32_t)((uint32_t)(int32_t)*(int16_t *)p >> 1);
                text = (uint8_t *)s;
                bufwide = 1;
                goto L_82a0;
            }
            bufwide = 0;
            text = (uint8_t *)s;
            textlen = (int32_t)*(int16_t *)p;
            goto L_82a0;
        }

    L_7eb7:
        if ((flags & 0x830) == 0) flags |= 0x800;
    L_7ec3:
        {
            int32_t lim = precision;
            uint8_t *p, *q;
            if (lim == -1) lim = 0x7fffffff;
            p = (uint8_t *)CALL(Args_GetU32, (uint32_t)&args);
            text = p;
            if (flags & 0x810) {
                if (p == 0) {
                    p = GAME_VAR(uint8_t *, ADDR(Printf_DefaultNullText));
                    text = p;
                }
                bufwide = 1;
                q = p;
                for (;;) {
                    int32_t t = lim;
                    lim--;
                    if (t == 0) break;
                    if (*(uint16_t *)q == 0) break;
                    q += 2;
                }
                textlen = ((int32_t)((uint32_t)q - (uint32_t)p)) >> 1;
            } else {
                if (p == 0) {
                    p = GAME_VAR(uint8_t *, ADDR(Printf_NullText));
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
                textlen = (int32_t)((uint32_t)q - (uint32_t)p);
            }
            goto L_82a0;
        }

    L_8115:
        hexadd = 7;
    L_811c:
        textlen = 0x10;
        if (flags & 0x80) {
            prefix[0] = 0x30;
            prefix[1] = (char)(hexadd + 0x51);
            prefixlen = 2;
        }
        goto L_8186;

    L_817b:
        flags |= 0x40;
    L_817f:
        textlen = 10;
    L_8186:
        if (flags & 0x8000) {
            lo = CALL(Args_GetU64Low, (uint32_t)&args);
            hi = ((uint32_t *)args)[-1];
        } else if (flags & 0x20) {
            uint32_t v = CALL(Args_GetU32, (uint32_t)&args);
            if (flags & 0x40) {
                lo = (uint32_t)(int32_t)(int16_t)v;
                hi = (uint32_t)((int32_t)lo >> 31);
            } else {
                lo = v & 0xffff;
                hi = 0;
            }
        } else {
            lo = CALL(Args_GetU32, (uint32_t)&args);
            if (flags & 0x40) hi = (uint32_t)((int32_t)lo >> 31);
            else hi = 0;
        }
        if ((flags & 0x40) && (int32_t)hi < 0) {
            uint32_t c = (lo != 0);
            lo = (uint32_t)(-(int32_t)lo);
            hi = (uint32_t)(-(int32_t)(hi + c));
            flags |= 0x100;
        }
        if (!(flags & 0x8000)) hi = 0;
        if (precision < 0) precision = 1;
        else flags &= 0xfffffff7;
        if ((lo | hi) == 0) prefixlen = 0;
        text = (uint8_t *)buf + 0x1ff;
        for (;;) {
            int32_t t = precision;
            uint32_t rem;
            int32_t dig;
            precision--;
            if (!(t > 0)) {
                if ((lo | hi) == 0) break;
            }
            rem = DivSmall64_5c7c96(&hi, &lo, (uint32_t)textlen);
            dig = (int32_t)rem + 0x30;
            if (dig > 0x39) dig += hexadd;
            *text = (uint8_t)dig;
            text--;
        }
        textlen = (int32_t)((uint32_t)((uint8_t *)buf + 0x1ff) - (uint32_t)text);
        text++;
        if (flags & 0x200) {
            if (*text != 0x30 || textlen == 0) {
                text--;
                textlen++;
                *text = 0x30;
            }
        }

    L_82a0:
        if (no_output == 0) {
            if (flags & 0x40) {
                if (flags & 0x100) {
                    prefix[0] = 0x2d;
                    prefixlen = 1;
                } else if (flags & 1) {
                    prefix[0] = 0x2b;
                    prefixlen = 1;
                } else if (flags & 2) {
                    prefix[0] = 0x20;
                    prefixlen = 1;
                }
            }
            pad = fldwidth - prefixlen - textlen;
            if ((flags & 0xc) == 0) {
                CALL(Stream_PutCharRepeat, 0x20, (uint32_t)pad, stream, (uint32_t)&charsout);
            }
            CALL(Stream_PutChars, (uint32_t)prefix, (uint32_t)prefixlen, stream, (uint32_t)&charsout);
            if ((flags & 8) && !(flags & 4)) {
                CALL(Stream_PutCharRepeat, 0x30, (uint32_t)pad, stream, (uint32_t)&charsout);
            }
            if (bufwide != 0 && textlen > 0) {
                int32_t rest = textlen - 1;
                uint8_t *w = text;
                uint32_t upper = (uint32_t)textlen & 0xffff0000u;
                for (;;) {
                    uint32_t wc = upper | *(uint16_t *)w;
                    int32_t n;
                    int32_t t;
                    w += 2;
                    n = (int32_t)CALL(CRT_WctombLocked, (uint32_t)mbbuf, wc);
                    if (n <= 0) break;
                    CALL(Stream_PutChars, (uint32_t)mbbuf, (uint32_t)n, stream, (uint32_t)&charsout);
                    t = rest;
                    rest--;
                    if (t == 0) break;
                }
            } else {
                CALL(Stream_PutChars, (uint32_t)text, (uint32_t)textlen, stream, (uint32_t)&charsout);
            }
            if (flags & 4) {
                CALL(Stream_PutCharRepeat, 0x20, (uint32_t)pad, stream, (uint32_t)&charsout);
            }
        }

    next_char:
        ch = (int8_t)*fmt;
        fmt++;
        if (ch == 0) return charsout;
    }
}
