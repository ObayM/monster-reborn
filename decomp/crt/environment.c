/* Command line and environment */
#include "../decomp.h"

/* skips the program name in the command line and following whitespace */
GAME_FN(0x5cc790, CDECLCALL, uint8_t *, CmdLine_SkipProgramName, (void)) {
    uint8_t *p;
    uint8_t c;

    if (Codepage_InitGuard == 0) {
        CALL(Crt_InitMbCp);
    }

    p = (uint8_t *)Crt_CommandLine;
    c = *p;
    if (c == 0x22) {
        for (;;) {
            c = *++p;
            if (c == 0x22 || c == 0) break;
            if (CALL(Char_TestFlag4, c) != 0) p++;
        }
        if (*p == 0x22) p++;
    } else if (c > 0x20) {
        while (*++p > 0x20) ;
    }

    while (*p != 0 && *p <= 0x20) p++;
    return p;
}

/* CRT: build the __environ array by copying strings from the raw environment block */
GAME_FN(0x5cc7e8, CDECLCALL, void, Environ_Setup, (void)) {
    char *p;
    uint32_t *out;
    int count = 0;

    if (Codepage_InitGuard == 0) {
        CALL(Crt_InitMbCp);
    }
    p = GAME_VAR(char *, ADDR(Env_RawBlock));
    while (*p != '\0') {
        uint32_t len;
        if (*p != '=') {
            count++;
        }
        len = CALL(Crt_StrLen, p);
        p = p + len + 1;
    }
    out = (uint32_t *)CALL(Crt_Malloc, (uint32_t)(count * 4 + 4));
    GAME_VAR(uint32_t *, ADDR(Env_Table)) = out;
    if (out == NULL) {
        CALL(Crt_FatalExit, 9);
    }
    p = GAME_VAR(char *, ADDR(Env_RawBlock));
    while (*p != '\0') {
        uint32_t len = CALL(Crt_StrLen, p) + 1;
        if (*p != '=') {
            uint32_t block = CALL(Crt_Malloc, len);
            *out = block;
            if (block == 0) {
                CALL(Crt_FatalExit, 9);
            }
            CALL(Crt_StrCopy, *out, (uint32_t)p);
            out++;
        }
        p += len;
    }
    CALL(Crt_Free, Env_RawBlock);
    GAME_VAR(char *, ADDR(Env_RawBlock)) = NULL;
    *out = 0;
    Environ_Initialized = 1;
}

/* CRT _setargv: builds argv from the command line */
GAME_FN(0x5cc8a1, CDECLCALL, uint32_t, Crt_SetArgv, (void)) {
    int32_t numargs, numchars;
    uint8_t *path = (uint8_t *)ADDR(Crt_ProgramPathBuffer);
    uint8_t *text, *buffer;

    if (Codepage_InitGuard == 0) {
        CALL(Crt_InitMbCp);
    }
    WIN32(GetModuleFileNameA, 0, path, 260);
    text = (uint8_t *)Crt_CommandLine;
    Crt_Argv = (uint32_t)path;
    if (*(char *)text == 0) {
        text = path;
    }
    CALL(Crt_ParseCommandLine, text, 0, 0, &numargs, &numchars);
    buffer = (uint8_t *)CALL(Crt_Malloc, numchars + numargs * 4);
    if (buffer == 0) {
        CALL(Crt_FatalExit, 8);
    }
    CALL(Crt_ParseCommandLine, text, (uint32_t *)buffer, buffer + numargs * 4, &numargs, &numchars);
    Crt_ArgvAnsi = (uint32_t)buffer;
    Crt_Argc = numargs - 1;
    return (uint32_t)(numargs - 1);
}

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

/* CRT helper: returns a malloc'd ANSI copy of the process environment block (double-NUL terminated) */
GAME_FN(0x5ccaee, CDECLCALL, char *, GetEnvironmentStringsA_Copy, (void)) {
    uint32_t state = Crt_EnvSourceType;
    uint16_t *wide = 0;
    char *narrow = 0;

    if (state == 0) {
        wide = (uint16_t *)WIN32(GetEnvironmentStringsW);
        if (wide != 0) {
            Crt_EnvSourceType = 1;
            goto from_wide;
        }
        narrow = (char *)WIN32(GetEnvironmentStrings);
        if (narrow == 0) return 0;
        Crt_EnvSourceType = 2;
        goto from_narrow;
    }
    if (state == 1) goto from_wide;
    if (state == 2) goto from_narrow;
    return 0;

from_wide:
    {
        uint16_t *scan;
        int32_t len;
        uint32_t size;
        char *result;
        if (wide == 0) {
            wide = (uint16_t *)WIN32(GetEnvironmentStringsW);
            if (wide == 0) return 0;
        }
        scan = wide;
        if (*wide != 0) {
            for (;;) {
                scan++;
                if (*scan != 0) continue;
                scan++;
                if (*scan != 0) continue;
                break;
            }
        }
        len = (int32_t)(((int32_t)((char *)scan - (char *)wide)) >> 1) + 1;
        size = WIN32(WideCharToMultiByte, 0, 0, wide, len, 0, 0, 0, 0);
        result = 0;
        if (size != 0) {
            char *buf = (char *)CALL(Crt_Malloc, size);
            if (buf != 0) {
                uint32_t written = WIN32(WideCharToMultiByte, 0, 0, wide, len, buf, size, 0, 0);
                result = buf;
                if (written == 0) {
                    CALL(Crt_Free, buf);
                    result = 0;
                }
            }
        }
        WIN32(FreeEnvironmentStringsW, wide);
        return result;
    }

from_narrow:
    {
        char *scan;
        uint32_t size;
        char *result;
        if (narrow == 0) {
            narrow = (char *)WIN32(GetEnvironmentStrings);
            if (narrow == 0) return 0;
        }
        scan = narrow;
        if (*narrow != 0) {
            for (;;) {
                scan++;
                if (*scan != 0) continue;
                scan++;
                if (*scan != 0) continue;
                break;
            }
        }
        size = (uint32_t)(scan - narrow) + 1;
        result = (char *)CALL(Crt_Malloc, size);
        if (result != 0) {
            CALL(Memory_MoveBlock, result, narrow, size);
        }
        WIN32(FreeEnvironmentStringsA, narrow);
        return result;
    }
}

/* The C library's getenv: the value of the named environment variable, or 0. */
GAME_FN(0x5cdcf1, CDECLCALL, uint32_t, CRT_GetEnv, (uint8_t *name)) {
    char **env = (char **)Env_Table;
    if (Environ_Initialized == 0) {
        return 0;
    }
    if (env == NULL) {
        if (Env_WideTable == 0) {
            return 0;
        }
        if (CALL(Env_ConvertWideListToMb) != 0) {
            return 0;
        }
        env = (char **)Env_Table;
        if (env == NULL) {
            return 0;
        }
    }
    if (name == NULL) {
        return 0;
    }
    uint32_t length = CALL(Crt_StrLen, name);
    for (;;) {
        char *entry = *env;
        if (entry == NULL) {
            return 0;
        }
        if (CALL(Crt_StrLen, entry) > length && entry[length] == '=') {
            if (CALL(String_CompareMbNoCase, entry, name, length) == 0) {
                return (uint32_t)*env + length + 1;
            }
        }
        env++;
    }
}

/* Converts each wide string in the NULL-terminated pointer list at *Env_WideTable to multibyte and
   passes it to Env_Set; returns 0 when the list ends, -1 on any failure. */
GAME_FN(0x5cf3ec, CDECLCALL, uint32_t, Env_ConvertWideListToMb, (void)) {
    uint32_t *pList = (uint32_t *)Env_WideTable;
    uint32_t wstr = pList[0];
    if (wstr == 0) {
        return 0;
    }
    for (;;) {
        uint32_t n = WIN32(WideCharToMultiByte, 1u, 0u, wstr, 0xffffffffu, 0u, 0u, 0u, 0u);
        if (n == 0) {
            return 0xffffffffu;
        }
        uint32_t buf = CALL(Crt_Malloc, n);
        if (buf == 0) {
            return 0xffffffffu;
        }
        uint32_t r = WIN32(WideCharToMultiByte, 1u, 0u, pList[0], 0xffffffffu, buf, n, 0u, 0u);
        if (r == 0) {
            return 0xffffffffu;
        }
        CALL(Env_Set, buf, 0u);
        uint32_t next = pList[1];
        pList++;
        if (next == 0) {
            break;
        }
        wstr = next;
    }
    return 0;
}

/* Parses "NAME=VALUE", records NAME in an internal string table, and mirrors it into the Win32 environment */
GAME_FN(0x5cfac3, CDECLCALL, uint32_t, Env_Set, (uint32_t nameval, uint32_t mirror)) {
    if (nameval == 0) return 0xffffffff;
    uint8_t *eq = (uint8_t *)CALL(String_FindCharMb, nameval, '=');
    if (eq == 0) return 0xffffffff;
    if (nameval == (uint32_t)eq) return 0xffffffff;

    int removing = (eq[1] == 0);

    /* the table still points at the startup environment: detach it into our own memory first */
    uint32_t table = Env_Table;
    if (table == Env_InitTable) {
        table = CALL(Array_ConvertCopy, table);
        Env_Table = table;
    }

    if (table == 0) {
        if (mirror == 0 || Env_WideTable == 0) {
            if (removing) return 0;
            table = CALL(Crt_Malloc, 4);
            Env_Table = table;
            if (table == 0) return 0xffffffff;
            *(uint32_t *)table = 0;
            if (Env_WideTable == 0) {
                uint32_t wide = CALL(Crt_Malloc, 4);
                Env_WideTable = wide;
                if (wide == 0) return 0xffffffff;
                *(uint32_t *)wide = 0;
            }
        } else {
            if (CALL(Env_ConvertWideListToMb) != 0) return 0xffffffff;
        }
    }

    uint32_t nameLen = (uint32_t)eq - nameval;
    uint32_t *entries = (uint32_t *)Env_Table;
    int32_t idx = (int32_t)CALL(StrList_FindKey, nameval, nameLen);

    if (idx < 0 || entries[0] == 0) {
        if (removing) return 0;
        uint32_t slot = (idx < 0) ? 0u - (uint32_t)idx : (uint32_t)idx;
        uint32_t *grown = (uint32_t *)CALL(Crt_Realloc, (uint32_t)entries, slot * 4 + 8);
        if (grown == 0) return 0xffffffff;
        grown[slot] = nameval;
        grown[slot + 1] = 0;
        Env_Table = (uint32_t)grown;
    } else if (!removing) {
        entries[idx] = nameval;
    } else {
        CALL(Crt_Free, entries[idx]);
        uint32_t count = idx;
        uint32_t *entry = entries + idx;
        while (*entry != 0) {
            *entry = entry[1];
            count++;
            entry++;
        }
        uint32_t *shrunk = (uint32_t *)CALL(Crt_Realloc, (uint32_t)entries, count * 4);
        if (shrunk != 0) Env_Table = (uint32_t)shrunk;
    }

    if (mirror != 0) {
        uint32_t len = CALL(Crt_StrLen, nameval);
        uint32_t buf = CALL(Crt_Malloc, len + 2);
        if (buf != 0) {
            CALL(Crt_StrCopy, buf, nameval);
            uint32_t eqInBuf = buf - nameval + (uint32_t)eq;
            *(uint8_t *)eqInBuf = 0;
            WIN32(SetEnvironmentVariableA, buf, removing ? 0 : eqInBuf + 1);
            CALL(Crt_Free, buf);
        }
    }
    return 0;
}

/* Finds the index of a key in a NULL-terminated global string array, matching case-insensitively up to keyLen. */
GAME_FN(0x5cfc4a, CDECLCALL, int32_t, StrList_FindKey, (const uint8_t *key, uint32_t keyLen)) {
    uint32_t *entry = (uint32_t *)Env_Table;
    const uint8_t *str = (const uint8_t *)*entry;

    while (str != 0) {
        if (CALL(String_CompareMbNoCase, key, str, keyLen) == 0) {
            uint8_t after = str[keyLen];
            if (after == '=' || after == '\0') {
                return (int32_t)((uint32_t)entry - Env_Table) >> 2;
            }
        }
        str = (const uint8_t *)*++entry;
    }

    int32_t delta = (int32_t)((uint32_t)entry - Env_Table);
    return -(delta >> 2);
}

/* builds a malloc'd copy of a NULL-terminated array, converting each element via Crt_StrDuplicate */
GAME_FN(0x5cfca2, CDECLCALL, uint32_t *, Array_ConvertCopy, (uint32_t *src)) {
    if (src == NULL) return NULL;

    uint32_t count = 0;
    if (src[0] != 0) {
        uint32_t *scan = src + 1;
        do {
            count++;
        } while (*scan++ != 0);
    }

    uint32_t *dst = (uint32_t *)CALL(Crt_Malloc, count * 4 + 4);
    if (dst == NULL) CALL(Crt_FatalExit, 9);

    uint32_t *out = dst;
    uint32_t item = src[0];
    while (item != 0) {
        src++;
        *out++ = CALL(Crt_StrDuplicate, item);
        item = *src;
    }
    *out = 0;
    return dst;
}
