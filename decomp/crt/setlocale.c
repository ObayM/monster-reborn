/* Setlocale and locale names */
#include "../decomp.h"

/* sets/queries locale category state (idx 0 parses "LC_XXX=value;..." spec or queries) under a global lock */
GAME_FN(0x5c4668, CDECLCALL, uint32_t, Locale_Configure, (int32_t idx, const char *spec))
{
    char *buf;
    uint32_t result;

    if (idx < 0 || idx > 5)
        return 0;

    buf = (char *)((uint8_t *)guest_frame() + 8);

    CALL(Crt_Lock, 0x13);
    Locale_SetterActive += 1;
    while (GAME_VAR(uint32_t, ADDR(Locale_ReaderCount)) != 0)
        WIN32(Sleep, 1);
    guest_shift(-4);

    if (idx != 0) {
        if (spec != NULL)
            result = CALL(Locale_InstallCategory, (uint32_t)idx, spec);
        else
            result = *(const uint32_t *)(ADDR(Locale_Categories) + (uint32_t)idx * 12);
    } else if (spec == NULL) {
        result = CALL(Locale_BuildCompositeString);
    } else if ((uint8_t)spec[0] == 'L' && (uint8_t)spec[1] == 'C' && (uint8_t)spec[2] == '_') {
        const char *s = spec;
        uint32_t count = 0;

        result = 0;
        for (;;) {
            const char *p, *t, *end;
            uint32_t len, n;
            uint32_t e;
            int32_t id;

            p = (const char *)CALL(Crt_StrFindAny, s, (const char *)ADDR(Locale_EqSemicolonStr));
            if (p == NULL)
                break;
            len = (uint32_t)(p - s);
            if (len == 0)
                break;
            if ((uint8_t)*p == ';')
                break;

            /* the category names: entry id-1 of Locale_Categories, 12 bytes each, name pointer at +8 */
            id = 1;
            e = ADDR(Locale_CategoryRecords);
            for (;;) {
                if (CALL(Crt_StrNCompare, *(const uint32_t *)e, s, len) == 0 &&
                    CALL(Crt_StrLen, *(const uint32_t *)e) == len)
                    break;
                id++;
                e += 12;
                if ((int32_t)e > 0x5f0dac)
                    break;
            }

            t = p + 1;
            n = CALL(Crt_StrSpanNotIn, t, (const char *)ADDR(Locale_SemicolonStr));
            if (n == 0 && (uint8_t)*t != ';')
                break;

            if (id <= 5) {
                CALL(Crt_StrNCopy, buf, t, n);
                buf[n] = '\0';
                if (CALL(Locale_InstallCategory, (uint32_t)id, buf) != 0)
                    count++;
            }

            end = t + n;
            if ((uint8_t)*end == '\0') {
                if (count != 0)
                    result = CALL(Locale_BuildCompositeString);
                break;
            }
            end++;
            if ((uint8_t)*end == '\0') {
                if (count != 0)
                    result = CALL(Locale_BuildCompositeString);
                break;
            }
            s = end;
        }
    } else {
        uint32_t count = 0;
        uint32_t flag = 1;
        uint32_t e;
        int32_t eidx;

        if (CALL(Locale_ResolveName, spec, buf, 0, 0, 0) == 0) {
            result = 0;
        } else {
            eidx = 0;
            e = ADDR(Locale_Categories);
            do {
                if (e != ADDR(Locale_Categories)) {   /* entry 0 is the composite string itself */
                    if (CALL(Crt_StrCmp, buf, *(const uint32_t *)e) == 0) {
                        count++;
                    } else if (CALL(Locale_InstallCategory, (uint32_t)eidx, buf) != 0) {
                        count++;
                    } else {
                        flag = 0;
                    }
                }
                e += 12;
                eidx++;
            } while ((int32_t)e <= 0x5f0db0);

            if (flag != 0) {
                result = CALL(Locale_BuildCompositeString);
                CALL(Crt_Free, GAME_VAR(uint32_t, ADDR(Locale_Categories)));
                GAME_VAR(uint32_t, ADDR(Locale_Categories)) = 0;
            } else if (count != 0) {
                result = CALL(Locale_BuildCompositeString);
            } else {
                result = 0;
            }
        }
    }

    CALL(Crt_Unlock, 0x13);
    Locale_SetterActive -= 1;
    return result;
}

/* Parses a string for slot idx, installs it in the per-slot table, and calls the slot's callback; rolls back if it fails */
GAME_FN(0x5c48ae, CDECLCALL, uint32_t, Locale_InstallCategory, (int32_t idx, uint32_t text)) {
    char name[132];
    uint8_t oldWide[8];
    uint16_t wide[4];
    uint32_t codePage;
    uint32_t *entry = Locale_Categories + idx * 3;
    uint32_t *wideWord = &GAME_VAR(uint32_t, ADDR(Locale_CategoryFlags) + idx * 4);
    uint8_t *wideSlot = &GAME_VAR(uint8_t, ADDR(Locale_CategoryInfo) + idx * 6);

    if (CALL(Locale_ResolveName, text, name, wide, &codePage, idx) == 0)
        return 0;
    uint32_t copy = CALL(Crt_Malloc, CALL(Crt_StrLen, name) + 1);
    if (copy == 0)
        return 0;
    uint32_t oldName = *entry;
    uint32_t savedWord = *wideWord;
    CALL(Memory_MoveBlock, oldWide, wideSlot, 6);
    uint32_t savedCodePage = Locale_CodePage;
    *entry = CALL(Crt_StrCopy, copy, name);
    *wideWord = wide[0];
    CALL(Memory_MoveBlock, wideSlot, wide, 6);
    if (idx == 2)
        Locale_CodePage = codePage;
    if (idx == 1)
        Locale_CollateId = codePage;

    if (CALL_CDECL(entry[1]) != 0) {
        *entry = oldName;
        CALL(Crt_Free, copy);
        *wideWord = savedWord;
        Locale_CodePage = savedCodePage;
        return 0;
    }
    if (oldName != 0x5f0c64)
        CALL(Crt_Free, oldName);
    return *entry;
}

/* Builds the composite string from the category table behind the buffer pointer. If every entry's
 * second string matches the previous one, the buffer is freed and that string is returned. */
GAME_FN(0x5c49c9, CDECLCALL, uint32_t, Locale_BuildCompositeString, (void)) {
    const uint32_t *entries = &Locale_Categories[2];   /* three pointers per entry, the first two are strings */
    uint32_t all_same = 1;

    if (Locale_Categories[0] == 0) {
        Locale_Categories[0] = CALL(Crt_Malloc, 0x351);
    }
    *(uint8_t *)(uintptr_t)Locale_Categories[0] = 0;
    CALL(Locale_ConcatStrings, Locale_Categories[0], 3, entries[0], ADDR(Locale_EqualsStr), entries[1]);

    const uint32_t *entry = entries;
    for (uint32_t count = 0; count < 4; count++) {
        const uint32_t *next = entry + 3;
        CALL(Crt_StrAppend, Locale_Categories[0], ADDR(Locale_SemicolonStr));
        if (CALL(Crt_StrCmp, entry[1], next[1]) != 0) {
            all_same = 0;
        }
        CALL(Locale_ConcatStrings, Locale_Categories[0], 3, next[0], ADDR(Locale_EqualsStr), next[1]);
        entry = next;
    }

    if (!all_same) {
        return Locale_Categories[0];
    }
    CALL(Crt_Free, Locale_Categories[0]);
    Locale_Categories[0] = 0;
    return entries[4];
}

/* resolves a locale name (including the special "C" case), updates locale globals, and writes results to outputs */
GAME_FN(0x5c4a82, CDECLCALL, uint32_t, Locale_ResolveName,
        (const uint8_t *name, uint8_t *outName, uint16_t *outCategory, uint32_t *outCodePage))
{
    /* original stack buffer at [ebp-0x88]; esp after prologue is ebp-0x94, so offset 0xc */
    uint8_t *record = (uint8_t *)guest_frame() + 0xc;

    if (name == NULL) {
        return 0;
    }

    if (name[0] == 'C' && name[1] == '\0') {
        outName[1] = '\0';
        outName[0] = 'C';
        if (outCategory != NULL) {
            outCategory[0] = 0;
            outCategory[1] = 0;
            outCategory[2] = 0;
        }
        if (outCodePage != NULL) {
            *outCodePage = 0;
        }
        return (uint32_t)outName;
    }

    if (CALL(Crt_StrCmp, 0x5f0cec, name) != 0) {
        if (CALL(Crt_StrCmp, 0x5f0c68, name) != 0) {
            if (CALL(Locale_ParseNameRecord, record, name) != 0) {
                return 0;
            }
            if (CALL(Locale_GetQualified, record, &GAME_VAR(uint16_t, ADDR(Locale_QualifiedName)), record) == 0) {
                return 0;
            }
            Locale_CurrentCodePage = Locale_LocaleId;
            CALL(Locale_CombineNameRecord, 0x5f0cec, record);
            if (name[0] == '\0') {
                CALL(Crt_StrCopy, 0x5f0c68, 0x5f0cec);
            } else {
                CALL(Crt_StrCopy, 0x5f0c68, name);
            }
        }
    }

    if (outCategory != NULL) {
        CALL(Memory_MoveBlock, outCategory, &GAME_VAR(uint16_t, ADDR(Locale_QualifiedName)), 6);
    }
    if (outCodePage != NULL) {
        CALL(Memory_MoveBlock, outCodePage, &Locale_CurrentCodePage, 4);
    }
    CALL(Crt_StrCopy, outName, 0x5f0cec);
    return ADDR(Locale_RecordName);
}

/* calls Crt_StrAppend(dest, string) once for each of the `count` variadic stack arguments */
GAME_FN(0x5c4b9a, CDECLCALL, void, Locale_ConcatStrings, (uint8_t *dest, int32_t count)) {
    if (count > 0) {
        uint32_t *arg = STACK_ARGS(uint32_t, 1);
        do {
            arg++;
            CALL(Crt_StrAppend, dest, *arg);
        } while (--count);
    }
}

/* parses a "name_ext.,suffix"-style string into a 0x88-byte record: three fields at 0x00, 0x40, 0x80 */
GAME_FN(0x5c4bbf, CDECLCALL, int32_t, Locale_ParseNameRecord, (char *dst, char *src)) {
    uint32_t field;
    CALL(Crt_MemSet, dst, 0, 0x88);
    if (*src == '\0') {
        return 0;
    }
    if (*src == '.' && src[1] != '\0') {
        CALL(Crt_StrCopy, dst + 0x80, src + 1);
        return 0;
    }
    field = 0;
    for (;;) {
        int32_t count = (int32_t)CALL(Crt_StrSpanNotIn, src, STR(0x5ddd40, "_.,"));
        char sep;
        char *after;
        char *to;
        if (count == 0) {
            return -1;
        }
        after = src + count;
        sep = *after;
        if (field == 0) {
            if (count >= 0x40) return -1;
            if (sep == '.') return -1;
            to = dst;
        } else if (field == 1) {
            if (count >= 0x40) return -1;
            if (sep == '_') return -1;
            to = dst + 0x40;
        } else if (field == 2) {
            if (sep != '\0' && sep != ',') return -1;
            to = dst + 0x80;
        } else {
            return -1;
        }
        CALL(Crt_StrNCopy, to, src, count);
        if (sep == ',') return 0;
        if (sep == '\0') return 0;
        field++;
        src = after + 1;
    }
}

/* copies the name, then appends the extension and suffix fields when they are not empty */
GAME_FN(0x5c4c8b, CDECLCALL, uint32_t, Locale_CombineNameRecord, (uint8_t *dst, uint8_t *record)) {
    uint32_t result;
    CALL(Crt_StrCopy, dst, record);
    if (record[0x40] != 0)
        CALL(Locale_ConcatStrings, dst, 2, ADDR(Locale_UnderscoreStr), record + 0x40);
    result = (uint32_t)(record + 0x80);
    if (record[0x80] != 0)
        result = CALL(Locale_ConcatStrings, dst, 2, ADDR(Shared_CurrentDirName), record + 0x80);
    return result;
}

/* CRT-style wrapper: takes a lock (0x13) only if a locale change is active, otherwise protects the read with a counter */
GAME_FN(0x5c4cde, CDECLCALL, uint32_t, String_MbstowcsThreadSafe, (uint16_t *dest, const uint8_t *src, uint32_t count)) {
    int locked = 0;
    uint32_t result;
    WIN32(InterlockedIncrement, ADDR(Locale_ReaderCount));
    if (Locale_SetterActive != 0) {
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
        CALL(Crt_Lock, 0x13);
        locked = 1;
    }
    result = CALL(String_Mbstowcs, dest, src, count);
    if (locked)
        CALL(Crt_Unlock, 0x13);
    else
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
    return result;
}

/* The C library's mbstowcs: converts to wide characters, or only counts them when dest is NULL. */
GAME_FN(0x5c4d3b, CDECLCALL, uint32_t, String_Mbstowcs, (uint16_t *dest, const uint8_t *src, uint32_t count)) {
    if (dest == NULL) {
        if (Locale_CtypeId == 0) {
            return CALL(Crt_StrLen, src);
        }
        uint32_t written = WIN32(MultiByteToWideChar, Locale_CodePage, 9, src, -1, 0, 0);
        if (written != 0) {
            return written - 1;
        }
    } else {
        if (count == 0) {
            return 0;
        }
        if (Locale_CtypeId == 0) {
            uint32_t i = 0;
            do {
                *dest = (uint16_t)src[i];
                if (src[i] == 0) {
                    return i;
                }
                i++;
                dest++;
            } while (i < count);
            return i;
        }
        uint32_t written = WIN32(MultiByteToWideChar, Locale_CodePage, 9, src, -1, dest, count);
        if (written != 0) {
            return written - 1;
        }
        /* the buffer is too small: find how many bytes fit and convert only those */
        if (WIN32(GetLastError) == 0x7a) {
            const uint8_t *end = src;
            uint32_t room = count - 1;
            while (*end != 0) {
                if (((uint8_t *)Ctype_Table)[(uint32_t)*end * 2 + 1] & 0x80) {
                    end++;
                }
                end++;
                if (room-- == 0) {
                    break;
                }
            }
            written = WIN32(MultiByteToWideChar, Locale_CodePage, 1, src, (uint32_t)(end - src), dest, count);
            if (written != 0) {
                return written;
            }
        }
    }
    uint32_t *error = (uint32_t *)CALL(Crt_GetErrnoPtr);
    *error = 0x2a;
    return 0xffffffff;
}
