#include "../decomp.h"

/* CRT command-line parser: splits a command line into argv pointers and a character buffer */
GAME_FN(0x5cc93a, CDECLCALL, void, Crt_ParseCommandLine, (uint8_t *p, uint32_t *argv, uint8_t *args, uint32_t *numargs, uint32_t *numchars)) {
    uint32_t inquote;
    uint8_t ch;

    *numchars = 0;
    *numargs = 1;
    if (argv) {
        *argv++ = (uint32_t)args;
    }

    if (*p == '"') {
        for (;;) {
            ch = p[1];
            p++;
            if (ch == '"' || ch == 0) break;
            if (Codepage_LeadByteFlags[ch] & 4) {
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
        if (*p == '"') p++;
    } else {
        for (;;) {
            (*numchars)++;
            if (args) {
                *args++ = *p;
            }
            ch = *p;
            p++;
            if (Codepage_LeadByteFlags[ch] & 4) {
                (*numchars)++;
                if (args) {
                    *args++ = *p;
                }
                p++;
            }
            if (ch == ' ' || ch == 0 || ch == '\t') break;
        }
        if (ch == 0) {
            p--;
        } else if (args) {
            args[-1] = 0;
        }
    }

    inquote = 0;
    while (*p != 0) {
        while (*p == ' ' || *p == '\t') p++;
        if (*p == 0) break;
        if (argv) {
            *argv++ = (uint32_t)args;
        }
        (*numargs)++;

        for (;;) {
            uint32_t copychar = 1;
            uint32_t backslashes = 0;
            while (*p == '\\') {
                p++;
                backslashes++;
            }
            if (*p == '"') {
                if ((backslashes & 1) == 0) {
                    if (inquote && p[1] == '"') {
                        p++;
                    } else {
                        copychar = 0;
                    }
                    inquote = (inquote == 0);
                }
                backslashes >>= 1;
            }
            while (backslashes != 0) {
                if (args) {
                    *args++ = '\\';
                }
                (*numchars)++;
                backslashes--;
            }
            ch = *p;
            if (ch == 0) break;
            if (!inquote && (ch == ' ' || ch == '\t')) break;
            if (copychar) {
                if (args) {
                    if (Codepage_LeadByteFlags[ch] & 4) {
                        *args++ = ch;
                        p++;
                        (*numchars)++;
                    }
                    *args++ = *p;
                } else {
                    if (Codepage_LeadByteFlags[ch] & 4) {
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
