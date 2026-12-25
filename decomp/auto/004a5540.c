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
    return p ? p : ADDR(String_Empty);
}

/* inline refcount release of a string temp's buffer (pointer at +4) */
static void tmprel_4a5540(uint32_t *t, int zero) {
    uint32_t p = t[1];
    if (p != 0) {
        uint8_t c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
    if (zero) {
        t[1] = 0; t[2] = 0; t[3] = 0;
    }
}

/* Next matching file, going into folders and .dat archives. */
GAME_FN(0x4a5540, THISCALL, uint32_t, FileFinder_Next, (uint8_t *t, uint8_t *s)) {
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
            r = CALL(FileFinder_Next, c, s);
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
                r = WIN32(ReadFile, FIELD(uint32_t, t, 0x34), buf1, 0x28, &nread, 0);
                if (r == 0) {
                    WIN32(CloseHandle, FIELD(uint32_t, t, 0x34));
                    FIELD(uint32_t, t, 0x34) = 0xFFFFFFFF;
                    goto top;
                }
                len = sl_4a5540(buf1);
                CALL(String_AssignN, s, buf1, len);
            } else if (mode == 1) {
                r = WIN32(ReadFile, FIELD(uint32_t, t, 0x34), buf2, 0x2c, &nread, 0);
                if (r == 0) {
                    WIN32(CloseHandle, FIELD(uint32_t, t, 0x34));
                    FIELD(uint32_t, t, 0x34) = 0xFFFFFFFF;
                    goto top;
                }
                len = sl_4a5540(buf2);
                CALL(String_AssignN, s, buf2, len);
            } else if (mode == 2) {
                r = WIN32(ReadFile, FIELD(uint32_t, t, 0x34), buf3, 0x10c, &nread, 0);
                if (r == 0) {
                    WIN32(CloseHandle, FIELD(uint32_t, t, 0x34));
                    FIELD(uint32_t, t, 0x34) = 0xFFFFFFFF;
                    goto top;
                }
                src = CALL(String_SwapNibbles, buf3);
                len = sl_4a5540((const uint8_t *)src);
                if (CALL(String_Reserve, s, len, 1) & 0xff) {
                    cp_4a5540((uint8_t *)FIELD(uint32_t, s, 4), (const uint8_t *)src, len);
                    CALL(String_SetLength, s, len);
                }
            }
            {
                uint32_t a = dflt_4a5540(FIELD(uint32_t, t, 8));
                uint32_t b = dflt_4a5540(FIELD(uint32_t, s, 4));
                if (CALL(String_WildcardMatch, b, a) & 0xff) {
                    tmp = CALL(String_Concat, tA, t + 0x40, s);
                    CALL(String_AssignSub, s, tmp, 0, String_NoPosition);
                    CALL(String_Tidy, tA, 1);
                    if (!(CALL_THIS(AT_File_CanOpen, t, s) & 0xff)) return 0;
                }
            }
            k = FIELD(uint32_t, t, 0x38);
            FIELD(uint32_t, t, 0x38) = k - 1;
        }
        WIN32(CloseHandle, FIELD(uint32_t, t, 0x34));
        FIELD(uint32_t, t, 0x34) = 0xFFFFFFFF;
    }

    h = FIELD(uint32_t, t, 0x24);
    if (h == 0xFFFFFFFF) {
        tmp = CALL(String_ConcatCStr, tA, t + 0x14, STR(0x5eca00, "\\*.*"));
        p = dflt_4a5540(FIELD(uint32_t, tmp, 4));
        h = WIN32(FindFirstFileA, p, fd);
        FIELD(uint32_t, t, 0x24) = h;
        CALL(String_Tidy, tA, 1);
        if (FIELD(uint32_t, t, 0x24) == 0xFFFFFFFF) goto done;
    } else {
        r = WIN32(FindNextFileA, h, fd);
        if (r == 0) goto done;
    }
    len = sl_4a5540(fd + 0x2c);
    if (CALL(String_Reserve, s, len, 1) & 0xff) {
        cp_4a5540((uint8_t *)FIELD(uint32_t, s, 4), fd + 0x2c, len);
        CALL(String_SetLength, s, len);
    }

    if (FIELD(uint8_t, t, 0x30) == 0 && (FIELD(uint32_t, fd, 0) & 0x10)) {
        len = sl_4a5540((const uint8_t *)ADDR(Shared_CurrentDirName));
        r = CALL(String_CompareSub, s, 0, FIELD(uint32_t, s, 8), ADDR(Shared_CurrentDirName), len);
        if (r == 0) goto top;
        len = sl_4a5540((const uint8_t *)STR(0x5ec9fc, ".."));
        r = CALL(String_CompareSub, s, 0, FIELD(uint32_t, s, 8), STR(0x5ec9fc, ".."), len);
        if (r == 0) goto top;
        if (FIELD(uint8_t, t, 0x28) == 0) goto top;
        p = CALL(Mem_Alloc, 0x54);
        if (p != 0) p = CALL(FileFinder_Construct, p);
        FIELD(uint32_t, t, 0x2c) = p;
        FIELD(uint8_t, p, 0x28) = FIELD(uint8_t, t, 0x28);
        FIELD(uint8_t, FIELD(uint32_t, t, 0x2c), 0x29) = FIELD(uint8_t, t, 0x29);
        CALL(FileFinder_SetPattern, FIELD(uint32_t, t, 0x2c), t + 4);
        tmp = CALL(String_ConcatCStr, tA, t + 0x14, ADDR(Path_Backslash));
        tmp = CALL(String_Concat, tB, tmp, s);
        CALL(FileFinder_SetFolder, FIELD(uint32_t, t, 0x2c), tmp);
        CALL(String_Tidy, tB, 1);
        CALL(String_Tidy, tA, 1);
        goto top;
    }

    if ((int32_t)FIELD(uint32_t, t, 0x3c) >= 1 && FIELD(uint8_t, t, 0x28) != 0) {
        p = dflt_4a5540(FIELD(uint32_t, s, 4));
        if (CALL(String_WildcardMatch, p, STR(0x5ec9f4, "*.dat")) & 0xff) {
            tmp = CALL(String_ConcatCStr, tA, t + 0x14, ADDR(Path_Backslash));
            tmp = CALL(String_Concat, tB, tmp, s);
            p = dflt_4a5540(FIELD(uint32_t, tmp, 4));
            h = WIN32(CreateFileA, p, 0x80000000, 1, 0, 3, 0x80, 0);
            FIELD(uint32_t, t, 0x34) = h;
            CALL(String_Tidy, tB, 1);
            CALL(String_Tidy, tA, 1);
        }
    }

    if (FIELD(uint32_t, t, 0x34) != 0xFFFFFFFF) {
        hdr[8] = 0;
        r = WIN32(ReadFile, FIELD(uint32_t, t, 0x34), hdr, 8, &nread, 0);
        if (r == 0) {
            WIN32(CloseHandle, FIELD(uint32_t, t, 0x34));
            FIELD(uint32_t, t, 0x34) = 0xFFFFFFFF;
        } else {
            const uint8_t *a = hdr;
            const uint8_t *b = (const uint8_t *)STR(0x5ec9e8, "KCEJYUGI");
            int diff = 0;
            for (;;) {
                if (*a != *b) { diff = 1; break; }
                if (*a == 0) break;
                a++; b++;
            }
            if (!diff) {
                FIELD(uint32_t, t, 0x3c) = 2;
                r = WIN32(ReadFile, FIELD(uint32_t, t, 0x34), t + 0x38, 4, &nread, 0);
                if (r != 0) {
                    uint8_t ch = 0x2e;
                    uint32_t dat;
                    uint32_t oldp;
                    pos = CALL(String_RFind, s, &ch, String_NoPosition, 1);
                    lim = String_NoPosition;
                    if (FIELD(uint32_t, s, 8) < pos) CALL(String_ThrowOutOfRange);
                    oldp = FIELD(uint32_t, s, 4);
                    if (oldp != 0 && *(uint8_t *)(oldp - 1) != 0 && *(uint8_t *)(oldp - 1) != 0xff) {
                        CALL(String_Tidy, s, 1);
                        len = sl_4a5540((const uint8_t *)oldp);
                        CALL(String_AssignN, s, oldp, len);
                    }
                    dat = FIELD(uint32_t, s, 8) - pos;
                    if (dat < lim) lim = dat;
                    if (lim != 0) {
                        uint32_t sp = FIELD(uint32_t, s, 4);
                        CALL(Mem_MoveBytes, sp + pos, sp + lim + pos, FIELD(uint32_t, s, 8) - lim - pos);
                        n = FIELD(uint32_t, s, 8) - lim;
                        if (CALL(String_Reserve, s, n, 0) & 0xff) {
                            CALL(String_SetLength, s, n);
                        }
                    }
                    tmp = CALL(String_ConcatCStr, tA, t + 0x14, ADDR(Path_Backslash));
                    tmp = CALL(String_Concat, tB, tmp, s);
                    tmp = CALL(String_ConcatCStr, tC, tmp, ADDR(Path_Backslash));
                    CALL(String_AssignSub, t + 0x40, tmp, 0, String_NoPosition);
                    tmprel_4a5540(tC, 1);
                    tmprel_4a5540(tB, 1);
                    tmprel_4a5540(tA, 1);
                    goto top;
                }
            }
            WIN32(CloseHandle, FIELD(uint32_t, t, 0x34));
            FIELD(uint32_t, t, 0x34) = 0xFFFFFFFF;
        }
    }
    {
        uint32_t a = dflt_4a5540(FIELD(uint32_t, t, 8));
        uint32_t b = dflt_4a5540(FIELD(uint32_t, s, 4));
        if (!(CALL(String_WildcardMatch, b, a) & 0xff)) goto top;
    }

    tmp = CALL(String_ConcatCStr, tA, t + 0x14, ADDR(Path_Backslash));
    tmp = CALL(String_Concat, tB, tmp, s);
    {
        uint32_t tl = FIELD(uint32_t, tmp, 8);
        uint32_t dat = String_NoPosition;
        n = tl;
        if (dat < n) n = dat;
        if ((uint32_t)s == tmp) {
            CALL(String_Erase, s, n, dat);
            CALL(String_Erase, s, 0, 0);
        } else {
            if (n != 0 && n == tl) {
                p = dflt_4a5540(FIELD(uint32_t, tmp, 4));
                if (*(uint8_t *)(p - 1) < 0xfe) {
                    CALL(String_Tidy, s, 1);
                    p = dflt_4a5540(FIELD(uint32_t, tmp, 4));
                    FIELD(uint32_t, s, 4) = p;
                    FIELD(uint32_t, s, 8) = FIELD(uint32_t, tmp, 8);
                    FIELD(uint32_t, s, 12) = FIELD(uint32_t, tmp, 12);
                    *(uint8_t *)(p - 1) = (uint8_t)(*(uint8_t *)(p - 1) + 1);
                    goto cleanup;
                }
            }
            if (CALL(String_Reserve, s, n, 1) & 0xff) {
                src = dflt_4a5540(FIELD(uint32_t, tmp, 4));
                cp_4a5540((uint8_t *)FIELD(uint32_t, s, 4), (const uint8_t *)src, n);
                CALL(String_SetLength, s, n);
            }
        }
    }
cleanup:
    tmprel_4a5540(tB, 1);
    tmprel_4a5540(tA, 0);
    FIELD(uint8_t, t, 0x31) = (uint8_t)((FIELD(uint32_t, fd, 0) >> 4) & 1);
    return 0;

done:
    CALL(FileFinder_Close, t);
    return 1;
}
