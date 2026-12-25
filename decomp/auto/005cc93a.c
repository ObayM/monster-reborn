#include "../decomp.h"

/* CRT command-line parser: splits a command line into argv pointers and a character buffer */
GAME_FN(0x5cc93a, CDECLCALL, void, Crt_ParseCommandLine, (uint8_t *p, uint32_t *argv, uint8_t *args, uint32_t *numargs, uint32_t *numchars)) {
    uint32_t inquote;
    uint32_t copychar;
    uint32_t bs;
    uint8_t dl;

    *numchars = 0;
    *numargs = 1;
    if (argv) {
        *argv++ = (uint32_t)args;
    }

    if (*p == 0x22) {
        for (;;) {
            dl = p[1];
            p++;
            if (dl == 0x22 || dl == 0) break;
            if (*(uint8_t *)(ADDR(Codepage_LeadByteFlags) + dl) & 4) {
                (*numchars)++;
                if (args) {
                    *args++ = *p;
                    p++;
                }
            }
            (*numchars)++;
            if (args) {
                *args++ = *p;
            }
        }
        (*numchars)++;
        if (args) {
            *args++ = 0;
        }
        if (*p == 0x22) p++;
    } else {
        for (;;) {
            (*numchars)++;
            if (args) {
                *args++ = *p;
            }
            dl = *p;
            p++;
            if (*(uint8_t *)(ADDR(Codepage_LeadByteFlags) + dl) & 4) {
                (*numchars)++;
                if (args) {
                    *args++ = *p;
                }
                p++;
            }
            if (dl == 0x20) break;
            if (dl == 0) break;
            if (dl == 9) break;
        }
        if (dl == 0) {
            p--;
        } else if (args) {
            args[-1] = 0;
        }
    }

    inquote = 0;
    while (*p != 0) {
        while (*p == 0x20 || *p == 9) p++;
        if (*p == 0) break;
        if (argv) {
            *argv++ = (uint32_t)args;
        }
        (*numargs)++;

        for (;;) {
            copychar = 1;
            bs = 0;
            while (*p == 0x5c) {
                p++;
                bs++;
            }
            if (*p == 0x22) {
                if ((bs & 1) == 0) {
                    if (inquote && p[1] == 0x22) {
                        p++;
                    } else {
                        copychar = 0;
                    }
                    inquote = (inquote == 0);
                }
                bs >>= 1;
            }
            while (bs != 0) {
                if (args) {
                    *args++ = 0x5c;
                }
                (*numchars)++;
                bs--;
            }
            dl = *p;
            if (dl == 0) break;
            if (!inquote && (dl == 0x20 || dl == 9)) break;
            if (copychar) {
                if (args) {
                    if (*(uint8_t *)(ADDR(Codepage_LeadByteFlags) + dl) & 4) {
                        *args++ = dl;
                        p++;
                        (*numchars)++;
                    }
                    *args++ = *p;
                } else {
                    if (*(uint8_t *)(ADDR(Codepage_LeadByteFlags) + dl) & 4) {
                        p++;
                        (*numchars)++;
                    }
                }
                (*numchars)++;
            }
            p++;
        }

        if (args) {
            *args++ = 0;
        }
        (*numchars)++;
    }

    if (argv) {
        *argv = 0;
    }
    (*numargs)++;
}
