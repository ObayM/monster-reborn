#include "../decomp.h"

static uint32_t sl_4a5540(const uint8_t *p) {
    uint32_t n = 0;
    while (p[n]) n++;
    return n;
}

static void cp_4a5540(uint8_t *d, const uint8_t *s, uint32_t n) {
    uint32_t i;
    for (i = 0; i < n; i++) d[i] = s[i];
}

static uint32_t dflt_4a5540(uint32_t p) {
    return p ? p : 0x5da40c;
}

/* inline refcount release of a string temp's buffer (pointer at +4) */
static void tmprel_4a5540(uint32_t *t, int zero) {
    uint32_t p = t[1];
    if (p != 0) {
        uint8_t c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
    if (zero) {
        t[1] = 0; t[2] = 0; t[3] = 0;
    }
}

/* directory/archive enumerator: fetches the next file name into the string s */
GAME_FN(0x4a5540, THISCALL, uint32_t, sub_4a5540, (uint8_t *t, uint8_t *s)) {
    uint8_t buf1[40];
    uint8_t buf2[44];
    uint8_t buf3[268];
    uint8_t fd[320];
    uint8_t hdr[12];
    uint32_t nread;
    uint32_t tA[4], tB[4], tC[4];
    uint32_t k, r, len, h, n, pos, lim, tmp;
    uint32_t src, p;

top:
    {
        uint32_t c = FIELD(uint32_t, t, 0x2c);
        if (c != 0) {
            r = CALL(sub_4a5540, c, s);
            if (r == 0) return 0;
            c = FIELD(uint32_t, t, 0x2c);
            if (c != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, c, 0), 0), c, 1);
                FIELD(uint32_t, t, 0x2c) = 0;
            }
        }
    }
    if (FIELD(uint32_t, t, 0x34) != 0xFFFFFFFF) {
        k = FIELD(uint32_t, t, 0x38);
        FIELD(uint32_t, t, 0x38) = k - 1;
        while (k != 0) {
            uint32_t mode = FIELD(uint32_t, t, 0x3c);
            if (mode == 0) {
                r = CALL_STD(GAME_VAR(uint32_t, 0x5da198), FIELD(uint32_t, t, 0x34), buf1, 0x28, &nread, 0);
                if (r == 0) {
                    CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), FIELD(uint32_t, t, 0x34));
                    FIELD(uint32_t, t, 0x34) = 0xFFFFFFFF;
                    goto top;
                }
                len = sl_4a5540(buf1);
                CALL(String_AssignN, s, buf1, len);
            } else if (mode == 1) {
                r = CALL_STD(GAME_VAR(uint32_t, 0x5da198), FIELD(uint32_t, t, 0x34), buf2, 0x2c, &nread, 0);
                if (r == 0) {
                    CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), FIELD(uint32_t, t, 0x34));
                    FIELD(uint32_t, t, 0x34) = 0xFFFFFFFF;
                    goto top;
                }
                len = sl_4a5540(buf2);
                CALL(String_AssignN, s, buf2, len);
            } else if (mode == 2) {
                r = CALL_STD(GAME_VAR(uint32_t, 0x5da198), FIELD(uint32_t, t, 0x34), buf3, 0x10c, &nread, 0);
                if (r == 0) {
                    CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), FIELD(uint32_t, t, 0x34));
                    FIELD(uint32_t, t, 0x34) = 0xFFFFFFFF;
                    goto top;
                }
                src = CALL(Str_SwapNibbles, buf3);
                len = sl_4a5540((const uint8_t *)src);
                if (CALL(StrBuf_Reserve, s, len, 1) & 0xff) {
                    cp_4a5540((uint8_t *)FIELD(uint32_t, s, 4), (const uint8_t *)src, len);
                    CALL(sub_402960, s, len);
                }
            }
            {
                uint32_t a = dflt_4a5540(FIELD(uint32_t, t, 8));
                uint32_t b = dflt_4a5540(FIELD(uint32_t, s, 4));
                if (CALL(WildcardMatch_4a5ed0, b, a) & 0xff) {
                    tmp = CALL(StrCopyAppend_40eed0, tA, t + 0x40, s);
                    CALL(String_AssignSub, s, tmp, 0, GAME_VAR(uint32_t, 0x5da354));
                    CALL(RefString_Release, tA, 1);
                    if (!(CALL_THIS(AT_File_CanOpen, t, s) & 0xff)) return 0;
                }
            }
            k = FIELD(uint32_t, t, 0x38);
            FIELD(uint32_t, t, 0x38) = k - 1;
        }
        CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), FIELD(uint32_t, t, 0x34));
        FIELD(uint32_t, t, 0x34) = 0xFFFFFFFF;
    }

    h = FIELD(uint32_t, t, 0x24);
    if (h == 0xFFFFFFFF) {
        tmp = CALL(String_ConcatCStr_404300, tA, t + 0x14, 0x5eca00);
        p = dflt_4a5540(FIELD(uint32_t, tmp, 4));
        h = CALL_STD(GAME_VAR(uint32_t, 0x5da180), p, fd);
        FIELD(uint32_t, t, 0x24) = h;
        CALL(RefString_Release, tA, 1);
        if (FIELD(uint32_t, t, 0x24) == 0xFFFFFFFF) goto done;
    } else {
        r = CALL_STD(GAME_VAR(uint32_t, 0x5da184), h, fd);
        if (r == 0) goto done;
    }
    len = sl_4a5540(fd + 0x2c);
    if (CALL(StrBuf_Reserve, s, len, 1) & 0xff) {
        cp_4a5540((uint8_t *)FIELD(uint32_t, s, 4), fd + 0x2c, len);
        CALL(sub_402960, s, len);
    }

    if (FIELD(uint8_t, t, 0x30) == 0 && (FIELD(uint32_t, fd, 0) & 0x10)) {
        len = sl_4a5540((const uint8_t *)0x5ebb00);
        r = CALL(String_CompareSub, s, 0, FIELD(uint32_t, s, 8), 0x5ebb00, len);
        if (r == 0) goto top;
        len = sl_4a5540((const uint8_t *)0x5ec9fc);
        r = CALL(String_CompareSub, s, 0, FIELD(uint32_t, s, 8), 0x5ec9fc, len);
        if (r == 0) goto top;
        if (FIELD(uint8_t, t, 0x28) == 0) goto top;
        p = CALL(new_54a1d0, 0x54);
        if (p != 0) p = CALL(sub_4a5010, p);
        FIELD(uint32_t, t, 0x2c) = p;
        FIELD(uint8_t, p, 0x28) = FIELD(uint8_t, t, 0x28);
        FIELD(uint8_t, FIELD(uint32_t, t, 0x2c), 0x29) = FIELD(uint8_t, t, 0x29);
        CALL(Str_Assign_4a5230, FIELD(uint32_t, t, 0x2c), t + 4);
        tmp = CALL(String_ConcatCStr_404300, tA, t + 0x14, 0x5ec648);
        tmp = CALL(StrCopyAppend_40eed0, tB, tmp, s);
        CALL(String_AssignTrimSlash, FIELD(uint32_t, t, 0x2c), tmp);
        CALL(RefString_Release, tB, 1);
        CALL(RefString_Release, tA, 1);
        goto top;
    }

    if ((int32_t)FIELD(uint32_t, t, 0x3c) >= 1 && FIELD(uint8_t, t, 0x28) != 0) {
        p = dflt_4a5540(FIELD(uint32_t, s, 4));
        if (CALL(WildcardMatch_4a5ed0, p, 0x5ec9f4) & 0xff) {
            tmp = CALL(String_ConcatCStr_404300, tA, t + 0x14, 0x5ec648);
            tmp = CALL(StrCopyAppend_40eed0, tB, tmp, s);
            p = dflt_4a5540(FIELD(uint32_t, tmp, 4));
            h = CALL_STD(GAME_VAR(uint32_t, 0x5da190), p, 0x80000000, 1, 0, 3, 0x80, 0);
            FIELD(uint32_t, t, 0x34) = h;
            CALL(RefString_Release, tB, 1);
            CALL(RefString_Release, tA, 1);
        }
    }

    if (FIELD(uint32_t, t, 0x34) != 0xFFFFFFFF) {
        hdr[8] = 0;
        r = CALL_STD(GAME_VAR(uint32_t, 0x5da198), FIELD(uint32_t, t, 0x34), hdr, 8, &nread, 0);
        if (r == 0) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), FIELD(uint32_t, t, 0x34));
            FIELD(uint32_t, t, 0x34) = 0xFFFFFFFF;
        } else {
            const uint8_t *a = hdr;
            const uint8_t *b = (const uint8_t *)0x5ec9e8;
            int diff = 0;
            for (;;) {
                if (*a != *b) { diff = 1; break; }
                if (*a == 0) break;
                a++; b++;
            }
            if (!diff) {
                FIELD(uint32_t, t, 0x3c) = 2;
                r = CALL_STD(GAME_VAR(uint32_t, 0x5da198), FIELD(uint32_t, t, 0x34), t + 0x38, 4, &nread, 0);
                if (r != 0) {
                    uint8_t ch = 0x2e;
                    uint32_t dat;
                    uint32_t oldp;
                    pos = CALL(String_RFind, s, &ch, GAME_VAR(uint32_t, 0x5da354), 1);
                    lim = GAME_VAR(uint32_t, 0x5da354);
                    if (FIELD(uint32_t, s, 8) < pos) CALL(Xran_5c1d02);
                    oldp = FIELD(uint32_t, s, 4);
                    if (oldp != 0 && *(uint8_t *)(oldp - 1) != 0 && *(uint8_t *)(oldp - 1) != 0xff) {
                        CALL(RefString_Release, s, 1);
                        len = sl_4a5540((const uint8_t *)oldp);
                        CALL(String_AssignN, s, oldp, len);
                    }
                    dat = FIELD(uint32_t, s, 8) - pos;
                    if (dat < lim) lim = dat;
                    if (lim != 0) {
                        uint32_t sp = FIELD(uint32_t, s, 4);
                        CALL(memmove_5c38c0, sp + pos, sp + lim + pos, FIELD(uint32_t, s, 8) - lim - pos);
                        n = FIELD(uint32_t, s, 8) - lim;
                        if (CALL(StrBuf_Reserve, s, n, 0) & 0xff) {
                            CALL(sub_402960, s, n);
                        }
                    }
                    tmp = CALL(String_ConcatCStr_404300, tA, t + 0x14, 0x5ec648);
                    tmp = CALL(StrCopyAppend_40eed0, tB, tmp, s);
                    tmp = CALL(String_ConcatCStr_404300, tC, tmp, 0x5ec648);
                    CALL(String_AssignSub, t + 0x40, tmp, 0, GAME_VAR(uint32_t, 0x5da354));
                    tmprel_4a5540(tC, 1);
                    tmprel_4a5540(tB, 1);
                    tmprel_4a5540(tA, 1);
                    goto top;
                }
            }
            CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), FIELD(uint32_t, t, 0x34));
            FIELD(uint32_t, t, 0x34) = 0xFFFFFFFF;
        }
    }
    {
        uint32_t a = dflt_4a5540(FIELD(uint32_t, t, 8));
        uint32_t b = dflt_4a5540(FIELD(uint32_t, s, 4));
        if (!(CALL(WildcardMatch_4a5ed0, b, a) & 0xff)) goto top;
    }

    tmp = CALL(String_ConcatCStr_404300, tA, t + 0x14, 0x5ec648);
    tmp = CALL(StrCopyAppend_40eed0, tB, tmp, s);
    {
        uint32_t tl = FIELD(uint32_t, tmp, 8);
        uint32_t dat = GAME_VAR(uint32_t, 0x5da354);
        n = tl;
        if (dat < n) n = dat;
        if ((uint32_t)s == tmp) {
            CALL(String_Erase, s, n, dat);
            CALL(String_Erase, s, 0, 0);
        } else {
            if (n != 0 && n == tl) {
                p = dflt_4a5540(FIELD(uint32_t, tmp, 4));
                if (*(uint8_t *)(p - 1) < 0xfe) {
                    CALL(RefString_Release, s, 1);
                    p = dflt_4a5540(FIELD(uint32_t, tmp, 4));
                    FIELD(uint32_t, s, 4) = p;
                    FIELD(uint32_t, s, 8) = FIELD(uint32_t, tmp, 8);
                    FIELD(uint32_t, s, 12) = FIELD(uint32_t, tmp, 12);
                    *(uint8_t *)(p - 1) = (uint8_t)(*(uint8_t *)(p - 1) + 1);
                    goto cleanup;
                }
            }
            if (CALL(StrBuf_Reserve, s, n, 1) & 0xff) {
                src = dflt_4a5540(FIELD(uint32_t, tmp, 4));
                cp_4a5540((uint8_t *)FIELD(uint32_t, s, 4), (const uint8_t *)src, n);
                CALL(sub_402960, s, n);
            }
        }
    }
cleanup:
    tmprel_4a5540(tB, 1);
    tmprel_4a5540(tA, 0);
    FIELD(uint8_t, t, 0x31) = (uint8_t)((FIELD(uint32_t, fd, 0) >> 4) & 1);
    return 0;

done:
    CALL(sub_4a54b0, t);
    return 1;
}
