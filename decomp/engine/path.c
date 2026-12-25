/* The cached current directory */
#include "../types/game_file.h"

GAME_FN(0x540d30, THISCALL, uint32_t, CurrentDir_StaticInit, (void *self)) {
    CALL(CurrentDir_Construct, self);
    return CALL(CurrentDir_RegisterExit);
}

/* stashes the high byte of the object pointer in the shared string's allocator byte */
GAME_FN(0x540d40, THISCALL, void, CurrentDir_Construct, (void *self)) {
    Path_CurrentDir = (uint8_t)((uintptr_t)self >> 24);
    Path_CurrentDirText = 0;
    Path_CurrentDirLength = 0;
    Path_CurrentDirRoom = 0;
}

GAME_FN(0x540d60, CDECLCALL, uint32_t, CurrentDir_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_CurrentDir_Destroy);
}

/* one-time release/cleanup of a global reference-counted buffer */
GAME_FN(0x540d70, CDECLCALL, void, CurrentDir_Destroy, (void)) {
    uint8_t flag = Path_ExitGuards;

    if ((flag & 1) == 0) {
        Path_ExitGuards = flag | 1;

        uint32_t text = Path_CurrentDirText;
        if (text != 0) {
            uint8_t users = *(uint8_t *)(text - 1);
            if (users == 0 || users == 0xff) {
                CALL(Mem_Free, text - 1);
            } else {
                *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
            }
        }

        Path_CurrentDirText = 0;
        Path_CurrentDirLength = 0;
        Path_CurrentDirRoom = 0;
    }
}

/* fills a string object with a freshly generated temp file name */
GAME_FN(0x5411b0, CDECLCALL, uint32_t, Path_MakeTempName, (String *self))
{
    char path[260];
    char name[260];

    if (WIN32(GetTempPathA, 0x104u, path) == 0)
        return 2;
    if (WIN32(GetTempFileNameA, path, STR(0x5eca44, "YNE"), 0u, name) == 0)
        return 2;

    uint32_t n = 0;
    while (name[n] != '\0')
        n++;

    if (n > 0xfffffffdu)
        CALL(String_ThrowLengthError);

    uint8_t *users = (uint8_t *)self->text - 1;
    if (self->text != NULL && users[0] != 0 && users[0] != 0xff) {
        if (n == 0) {
            --*users;
            String_Reset(self);
            return 0;
        }
        CALL(String_Grow, self, n);
    } else {
        if (n == 0) {
            CALL(String_Tidy, self, 1);
            return 0;
        }
        if (self->room > 0x1fu || self->room < n) {
            CALL(String_Tidy, self, 1);
            CALL(String_Grow, self, n);
        }
    }

    char *dst = self->text;
    for (uint32_t i = 0; i < n; i++)
        dst[i] = name[i];
    self->length = n;
    self->text[n] = '\0';
    return 0;
}

typedef struct LocalString {
    uint8_t alloc;      /* 0x00 */
    uint8_t pad[3];     /* 0x01 */
    uint32_t ptr;       /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
    uint32_t extra;     /* 0x10 */
} LocalString;
_Static_assert(offsetof(LocalString, alloc) == 0 && offsetof(LocalString, ptr) == 4 &&
               offsetof(LocalString, len) == 8 && offsetof(LocalString, cap) == 0xc &&
               offsetof(LocalString, extra) == 0x10, "LocalString");

/* initializes the output string from a global string, lazily building the current-directory path if needed */
GAME_FN(0x5412d0, CDECLCALL, uint8_t *, Path_GetCurrentDir, (uint8_t *out)) {
    LocalString s;
    char buf[260];

    s.extra = 0;
    if (Path_CurrentDirLength == 0) {
        uint32_t length = 0;
        uint32_t ok;

        WIN32(GetCurrentDirectoryA, 0x104, buf);
        s.alloc = ORIG_STACK(uint8_t, 0x0b);
        while (buf[length] != 0) length++;

        s.ptr = 0;
        s.len = 0;
        s.cap = 0;

        ok = CALL(String_Reserve, (uint8_t *)&s, length, 1);
        if ((uint8_t)ok != 0) {
            uint32_t i;
            char *text = (char *)s.ptr;
            for (i = 0; i < length; i++) text[i] = buf[i];
            s.len = length;
            text[length] = 0;
        }

        CALL(Path_SetCurrentDir, &s);

        /* the written-out Text_Release */
        if (s.ptr != 0) {
            uint8_t *block = (uint8_t *)s.ptr - 1;
            uint8_t users = *block;
            if (users == 0 || users == 0xff) {
                CALL(Mem_Free, block);
            } else {
                *block = (uint8_t)(users - 1);
            }
        }
        /* the written-out String_Reset */
        s.ptr = 0;
        s.len = 0;
        s.cap = 0;
    }

    out[0] = Path_CurrentDir;
    FIELD(uint32_t, out, 4) = 0;
    FIELD(uint32_t, out, 8) = 0;
    FIELD(uint32_t, out, 0xc) = 0;
    CALL(String_AssignSub, out, ADDR(Path_CurrentDir), 0, String_NoPosition);
    return out;
}

/* string object: one leading byte, then data / length / capacity */
typedef struct TempString {
    uint8_t flag;     /* 0x00 */
    uint8_t pad[3];
    char *data;       /* 0x04 */
    uint32_t len;     /* 0x08 */
    uint32_t cap;     /* 0x0c */
} TempString;
_Static_assert(offsetof(TempString, data) == 4 && offsetof(TempString, len) == 8 && offsetof(TempString, cap) == 0xc, "TempString");

/* gets the current directory into a temporary string, passes it to Path_SetCurrentDir, then releases the string */
GAME_FN(0x541400, CDECLCALL, void, Path_UpdateCurrentDir, (void)) {
    TempString dir;
    char buf[260];
    uint32_t count;
    uint32_t i;

    dir.flag = 0;
    WIN32(GetCurrentDirectoryA, 0x104, buf);
    count = 0;
    while (buf[count] != '\0') count++;
    dir.data = NULL;
    dir.len = 0;
    dir.cap = 0;
    if ((uint8_t)CALL(String_Reserve, &dir, count, 1) != 0) {
        char *text = dir.data;
        for (i = 0; i < count; i++) text[i] = buf[i];
        dir.len = count;
        dir.data[count] = '\0';
    }
    CALL(Path_SetCurrentDir, &dir);
    if (dir.data != NULL) {
        uint8_t users = (uint8_t)dir.data[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, dir.data - 1);
        } else {
            dir.data[-1] = (char)(users - 1);
        }
    }
}

/* the byte in front of a string's text counts other owners: 0 means there is no counter,
 * 0xff means the buffer is already private */
static int Path_TextShared(const char *text)
{
    return text[-1] != 0 && (uint8_t)text[-1] != 0xff;
}

/* the text pointer of the global path; string calls can move the buffer, so it is read again after each */
static char *Path_Text(void)
{
    return GAME_VAR(char *, ADDR(Path_CurrentDirText));
}

/* normalizes the global path string (Path_CurrentDir): strips a leading quote, drops a file name
 * when the path holds a dot, and appends a trailing backslash if missing */
GAME_FN(0x5414e0, CDECLCALL, void, Path_SetCurrentDir, (String *path)) {
    uint32_t self = ADDR(Path_CurrentDir);

    if (path->length == 0)
        return;
    CALL(String_AssignSub, self, path, 0, String_NoPosition);

    /* force the text private so it cannot move under us */
    char *text = Path_Text();
    const char *first;
    if (text == 0) {
        first = (const char *)ADDR(String_Empty);
    } else {
        if (Path_TextShared(text))
            CALL(String_Reserve, self, Path_CurrentDirLength, 0);
        text = Path_Text();
        if (text)
            text[-1] = (char)0xff;
        first = Path_Text();
    }

    uint32_t dotPos;
    if (*first == '"') {
        text = Path_Text();
        if (text != 0 && Path_TextShared(text)) {
            /* copy the shared buffer away before it is edited; text still points at the old one */
            uint32_t count = 0;
            CALL(String_Tidy, self, 1);
            while (text[count] != 0)
                count++;
            CALL(String_AssignN, self, text, count);
        }
        text = Path_Text();
        if (Path_CurrentDirLength != 0) {
            uint32_t len = Path_CurrentDirLength;
            CALL(Mem_MoveBytes, text, text + 1, len - 1);
            uint32_t newLen = Path_CurrentDirLength - 1;
            if ((uint8_t)CALL(String_Reserve, self, newLen, 0) != 0) {
                text = Path_Text();
                Path_CurrentDirLength = newLen;
                text[newLen] = 0;
            }
        }
        /* looks for a dot, the mark of a file name; the one-character "." is built on the stack */
        uint32_t dot = ((uint32_t)(uintptr_t)path & ~0xffu) | '.';
        dotPos = CALL(String_Find, self, &dot, 0, 1);
    } else {
        dotPos = String_NoPosition;
    }

    if (dotPos != String_NoPosition) {
        CALL(Path_StripFileName, self);
        return;
    }

    /* make the text private again and look at its last character */
    text = Path_Text();
    if (text) {
        if (Path_TextShared(text))
            CALL(String_Reserve, self, Path_CurrentDirLength, 0);
        text = Path_Text();
        if (text) {
            text[-1] = (char)0xff;
            text = Path_Text();
        }
    }
    uint32_t len = Path_CurrentDirLength;
    char *end = text ? text + len : 0;
    char last = end[-1];
    if (last == '\\' || last == '/')
        return;
    if (String_NoPosition - len < 2) {
        CALL(String_ThrowLengthError);
        len = Path_CurrentDirLength;
    }
    uint32_t newLen = len + 1;
    if ((uint8_t)CALL(String_Reserve, self, newLen, 0) != 0) {
        text = Path_Text();
        *(text + Path_CurrentDirLength) = '\\';
        text = Path_Text();
        Path_CurrentDirLength = newLen;
        text[newLen] = 0;
    }
}

/* Strips the filename from a path string, leaving the directory part, or appends a backslash if there is none. */
GAME_FN(0x5416d0, CDECLCALL, uint32_t, Path_StripFileName, (String *self)) {
    uint8_t *buf = (uint8_t *)guest_frame() + 0x10;
    /* a spare slot on the original's stack, holding the separator before the last one */
    volatile uint32_t *prev_sep = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x30);
    uint8_t c;

    if (self->length == 0)
        return 1;
    CALL(String_Freeze, self);
    uint8_t *p = (uint8_t *)self->text;
    uint32_t head = CALL(String_Substr, self, buf, 0, 2);
    const uint8_t *seps = (const uint8_t *)STR(0x5eca48, "\\\\");
    uint32_t sep_count = 0;
    while (seps[sep_count] != 0)
        sep_count++;
    uint32_t unc = CALL(String_CompareSub, head, 0, ((String *)head)->length, seps, sep_count);
    CALL(String_Tidy, buf, 1);
    if (unc == 0) {
        /* a UNC path: the computer name is not a directory, so start after the two backslashes */
        p += 2;
        if (*p == 0)
            return 1;
        uint32_t lead = 0;
        while ((c = *p) != 0) {
            if (lead) {
                lead = 0;
                p++;
                continue;
            }
            if (GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags) + c) & 4) {
                lead = 1;
                p++;
                continue;
            }
            lead = 0;
            if (c == '\\' || c == '/') {
                p++;
                break;
            }
            p++;
        }
    }

    uint8_t *last = NULL;
    *prev_sep = 0;
    uint32_t lead = 0;
    while ((c = *p) != 0) {
        if (lead) {
            lead = 0;
            p++;
            continue;
        }
        if (GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags) + c) & 4) {
            lead = 1;
            p++;
            continue;
        }
        lead = 0;
        if (c == '\\' || c == '/') {
            *prev_sep = (uint32_t)last;
            last = p;
        }
        p++;
    }

    if (lead || p[-1] == '\\' || p[-1] == '/') {
        /* the path ends with a separator: drop the whole last component instead of the filename */
        if (*prev_sep == 0)
            return 1;
        uint8_t *text = (uint8_t *)self->text;
        if (text != NULL && text[-1] != 0 && text[-1] != 0xff)
            CALL(String_Reserve, self, self->length, 0);
        text = (uint8_t *)self->text;
        if (text != NULL)
            text[-1] = 0xff;
        uint32_t end = 0;
        text = (uint8_t *)self->text;
        if (text != NULL)
            end = (uint32_t)text + self->length;
        p = (uint8_t *)(uintptr_t)*prev_sep + 1;
        CALL(String_Freeze, self);
        uint32_t pos = (p != NULL) ? (uint32_t)(p - (uint8_t *)self->text) : 0;
        if (end != 0)
            end -= (uint32_t)p;
        if (self->length < pos)
            CALL(String_ThrowOutOfRange);
        CALL(Str_Unshare, self);
        uint32_t len = self->length;
        uint32_t avail = len - pos;
        if (avail < end)
            end = avail;
        if (end != 0) {
            uint8_t *base = (uint8_t *)self->text;
            CALL(Mem_MoveBytes, base + pos, base + end + pos, len - end - pos);
            uint32_t new_len = self->length - end;
            if ((uint8_t)CALL(String_Reserve, self, new_len, 0) != 0) {
                base = (uint8_t *)self->text;
                self->length = new_len;
                base[new_len] = 0;
            }
        }
        return 0;
    }
    if (last == NULL) {
        /* no separator anywhere: make it a directory by appending a backslash */
        uint32_t len = self->length;
        if (String_NoPosition - len <= 1)
            CALL(String_ThrowLengthError);
        uint32_t new_len = self->length + 1;
        if ((uint8_t)CALL(String_Reserve, self, new_len, 0) != 0) {
            uint8_t *base = (uint8_t *)self->text;
            base[self->length] = '\\';
            base = (uint8_t *)self->text;
            self->length = new_len;
            base[new_len] = 0;
        }
        return 0;
    }
    uint8_t *text = (uint8_t *)self->text;
    if (text != NULL && text[-1] != 0 && text[-1] != 0xff)
        CALL(String_Reserve, self, self->length, 0);
    text = (uint8_t *)self->text;
    if (text != NULL)
        text[-1] = 0xff;
    uint32_t end = 0;
    text = (uint8_t *)self->text;
    if (text != NULL)
        end = (uint32_t)text + self->length;
    last += 1;
    CALL(String_Freeze, self);
    uint32_t pos = (last != NULL) ? (uint32_t)(last - (uint8_t *)self->text) : 0;
    if (end == 0)
        CALL(String_Erase, self, pos, 0);
    else
        CALL(String_Erase, self, pos, end - (uint32_t)last);
    return 0;
}

/* puts the extension of the file's path into the string buf */
GAME_FN(0x5419c0, THISCALL, uint32_t, GameFile_GetExtension, (GameFile *file, String *buf)) {
    CALL(Path_GetExtension, buf, &file->path);
    return (uint32_t)buf;
}

/* puts the file name part of the file's path into the string dst */
GAME_FN(0x5419f0, THISCALL, uint32_t, GameFile_GetFileName, (GameFile *file, String *dst)) {
    CALL(Path_StripDir, dst, &file->path);
    return (uint32_t)dst;
}

/* copies the extension of src's file name, everything after the last '.', into the string out and returns out */
GAME_FN(0x541a20, CDECLCALL, uint8_t *, Path_GetExtension, (String *out, uint32_t src)) {
    String work = {0};
    String file = {0};
    uint32_t stripped, dot_pos, cut, rest, length;
    uint8_t *text, *scan;
    uint8_t users;

    work.alloc = (uint8_t)src;
    CALL(String_Tidy, &work, 0);
    stripped = CALL(Path_StripDir, &file, src);
    CALL(String_AssignSub, &work, stripped, 0, String_NoPosition);
    text = (uint8_t *)file.text;
    if (text != 0) {
        users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }

    /* the searched character sits on the original's stack frame */
    {
        uint8_t *dot = (uint8_t *)guest_frame() + 0x38;
        *dot = '.';
        dot_pos = CALL(String_RFind, &work, dot, String_NoPosition, 1);
    }

    cut = String_NoPosition;
    if (dot_pos == cut) {
        text = (uint8_t *)work.text;
        if (text != 0 && text[-1] != 0 && text[-1] != 0xff) {
            CALL(String_Tidy, &work, 1);
            scan = text;
            length = 0;
            while (*scan++ != 0) length++;
            CALL(String_AssignN, &work, text, length);
            text = (uint8_t *)work.text;
        }
        length = work.length;
        if (length < cut) cut = length;
        if (cut != 0) {
            CALL(Mem_MoveBytes, text, text + cut, length - cut);
            rest = work.length - cut;
            if ((uint8_t)CALL(String_Reserve, &work, rest, 0) != 0) {
                text = (uint8_t *)work.text;
                work.length = rest;
                text[rest] = 0;
            }
        }
    } else {
        text = (uint8_t *)work.text;
        cut = dot_pos + 1;
        if (text != 0 && text[-1] != 0 && text[-1] != 0xff) {
            CALL(String_Tidy, &work, 1);
            scan = text;
            length = 0;
            while (*scan++ != 0) length++;
            CALL(String_AssignN, &work, text, length);
            text = (uint8_t *)work.text;
        }
        length = work.length;
        if (length < cut) cut = length;
        if (cut != 0) {
            CALL(Mem_MoveBytes, text, text + cut, length - cut);
            rest = work.length - cut;
            if ((uint8_t)CALL(String_Reserve, &work, rest, 0) != 0) {
                CALL(String_SetLength, &work, rest);
            }
        }
    }

    out->alloc = work.alloc;
    CALL(String_Tidy, out, 0);
    CALL(String_AssignSub, out, &work, 0, String_NoPosition);
    CALL(String_Tidy, &work, 1);
    return (uint8_t *)out;
}

/* takes a string's text for ourselves: breaks a shared copy apart and marks it not to be shared */
static uint8_t *Unshare(String *s, uint8_t *text) {
    if (text) {
        uint8_t users = text[-1];
        if (users != 0 && users != 0xff) {
            CALL(String_Reserve, s, s->length, 0);
            text = (uint8_t *)s->text;
        }
        if (text) {
            text[-1] = 0xff;
            text = (uint8_t *)s->text;
        }
    }
    return text;
}

/* copies a path string, stripping everything up to and including the last '\\' or '/'; empty source yields a default constant string */
GAME_FN(0x541c30, CDECLCALL, String *, Path_StripDir, (String *ret, String *src)) {
    if (src->length == 0) {
        const char *blank = (const char *)ADDR(String_Blank);
        uint32_t count = 0;
        ret->alloc = (uint8_t)(uint32_t)ret;
        CALL(String_Tidy, ret, 0);
        while (blank[count]) count++;
        if ((uint8_t)CALL(String_Reserve, ret, count, 1)) {
            uint8_t *out = (uint8_t *)ret->text;
            uint32_t i;
            for (i = 0; i < count; i++) out[i] = (uint8_t)blank[i];
            ret->length = count;
            ret->text[count] = 0;
        }
        return ret;
    } else {
        String tmp;
        uint8_t *text, *scan, *lastSeparator;
        uint32_t leadByte;
        tmp.alloc = (uint8_t)(uint32_t)ret;
        CALL(String_Tidy, &tmp, 0);
        CALL(String_AssignSub, &tmp, src, 0, String_NoPosition);
        text = Unshare(&tmp, (uint8_t *)tmp.text);

        lastSeparator = NULL;
        scan = text;
        leadByte = 0;
        while (*scan != 0) {
            uint8_t ch = *scan;
            if (leadByte) {
                leadByte = 0;
                scan++;
            } else if (Codepage_LeadByteFlags[ch] & 4) {
                leadByte = 1;
                scan++;
            } else {
                leadByte = 0;
                if (ch == 0x5c || ch == 0x2f) lastSeparator = scan;
                scan++;
            }
        }

        if (lastSeparator != NULL) {
            uint32_t pos, count;
            text = Unshare(&tmp, text);
            lastSeparator++;
            CALL(String_Freeze, &tmp);
            if (text == NULL) pos = 0;
            else pos = (uint32_t)(text - (uint8_t *)tmp.text);
            if (lastSeparator == NULL) count = 0;
            else count = (uint32_t)(lastSeparator - text);
            CALL(String_Erase, &tmp, pos, count);
        }

        ret->alloc = tmp.alloc;
        ret->text = NULL;
        ret->length = 0;
        ret->room = 0;
        CALL(String_AssignSub, ret, &tmp, 0, String_NoPosition);
        {
            uint8_t *leftover = (uint8_t *)tmp.text;
            if (leftover != NULL) {
                uint8_t users = leftover[-1];
                if (users != 0 && users != 0xff) {
                    leftover[-1] = users - 1;
                    return ret;
                }
                CALL(Mem_Free, leftover - 1);
            }
        }
        return ret;
    }
}

typedef struct Str {
    uint8_t alloc;   /* 0x00 */
    uint8_t *ptr;    /* 0x04 */
    uint32_t len;    /* 0x08 */
    uint32_t res;    /* 0x0c */
} Str;
_Static_assert(offsetof(Str, ptr) == 4 && offsetof(Str, len) == 8 && offsetof(Str, res) == 0xc, "Str");

static uint32_t CStrLen(uint32_t addr) {
    uint32_t n = 0;
    while (GAME_VAR(uint8_t, addr + n) != 0) n++;
    return n;
}

/* erase up to n leading chars of the string */
static void EraseFront(Str *a, uint32_t n) {
    uint32_t len;
    uint8_t *p;
    uint32_t rem;
    CALL(Str_Unshare, a);
    len = a->len;
    if (len < n) {
        n = len;
        if (n == 0) return;
    }
    p = a->ptr;
    rem = len - n;
    CALL(Mem_MoveBytes, p, p + n, rem);
    rem = a->len - n;
    if ((uint8_t)CALL(String_Reserve, a, rem, 0) != 0) {
        CALL(String_SetLength, a, rem);
    }
}

/* normalizes a path string: resolves drive/current dir prefix, strips leading ../ ./ etc, converts '/' to '\\' */
GAME_FN(0x5422c0, CDECLCALL, Str *, Path_Normalize, (Str *out, Str *p2)) {
    uint8_t c91;
    Str A, T1, T2, T3, *part;
    int32_t r;
    uint32_t pos;
    uint32_t bl;
    uint8_t *esi;
    uint8_t *end;
    uint32_t skip;

    /* the allocator byte is never written */
    A.alloc = ORIG_STACK(uint8_t, 0xb);
    CALL(String_Tidy, &A, 0);
    r = (int32_t)CALL(String_CompareCStr, CALL(String_Substr, p2, &T1, 0, 2), STR(0x5eca48, "\\\\"));
    CALL(String_Tidy, &T1, 1);
    if (r == 0) {
        CALL(String_AssignSub, &A, p2, 0, String_NoPosition);
    } else {
        c91 = 0x3a;
        pos = CALL(String_Find, p2, (uint32_t)&c91, 0, 1);
        if (pos != String_NoPosition) {
            CALL(String_AssignSub, &A, p2, 0, String_NoPosition);
        } else {
            uint32_t rp;
            T1.alloc = c91;
            CALL(String_Tidy, &T1, 0);
            rp = CALL(Path_GetCurrentDir, &T2);
            CALL(String_AssignSub, &T1, rp, 0, String_NoPosition);
            CALL(String_Tidy, &T2, 1);
            CALL(String_AssignSub, &A, p2, 0, String_NoPosition);

            for (;;) {
                part = (Str *)CALL(String_Substr, &A, &T3, 0, 3);
                r = (int32_t)CALL(String_CompareSub, part, 0, part->len, STR(0x5eca5c, "..\\"), CStrLen(STR(0x5eca5c, "..\\")));
                if (r == 0) {
                    bl = 1;
                } else {
                    part = (Str *)CALL(String_Substr, &A, &T2, 0, 3);
                    r = (int32_t)CALL(String_CompareSub, part, 0, part->len, STR(0x5eca58, "../"), CStrLen(STR(0x5eca58, "../")));
                    bl = (r == 0);
                    CALL(String_Tidy, &T2, 1);
                }
                CALL(String_Tidy, &T3, 1);
                if (bl) {
                    CALL(Path_StripFileName, &T1);
                    EraseFront(&A, 3);
                    continue;
                }

                r = (int32_t)CALL(String_CompareCStr, CALL(String_Substr, &A, &T3, 0, 2), STR(0x5eca54, ".\\"));
                if (r == 0) {
                    bl = 1;
                } else {
                    r = (int32_t)CALL(String_CompareCStr, CALL(String_Substr, &A, &T2, 0, 2), STR(0x5eca50, "./"));
                    bl = (r == 0);
                    CALL(String_Tidy, &T2, 1);
                }
                CALL(String_Tidy, &T3, 1);
                if (bl) {
                    EraseFront(&A, 2);
                    continue;
                }

                if (A.len == 0) {
                    CALL(String_ThrowOutOfRange);
                }
                CALL(String_Freeze, &A);
                if ((GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags) + (uint32_t)A.ptr[0]) & 4) == 0) {
                    r = (int32_t)CALL(String_CompareCStr, CALL(String_Substr, &A, &T3, 0, 1), 0x5ec648);
                    if (r == 0) {
                        bl = 1;
                    } else {
                        part = (Str *)CALL(String_Substr, &A, &T2, 0, 1);
                        r = (int32_t)CALL(String_CompareSub, part, 0, part->len, 0x5eb634, CStrLen(0x5eb634));
                        bl = (r == 0);
                        CALL(String_Tidy, &T2, 1);
                    }
                    CALL(String_Tidy, &T3, 1);
                    if (bl) {
                        EraseFront(&A, 1);
                        continue;
                    }
                }
                break;
            }

            {
                uint32_t t = CALL(String_Concat, &T3, &T1, &A);
                CALL(String_AssignSub, &A, t, 0, String_NoPosition);
                CALL(String_Tidy, &T3, 1);
                CALL(String_Tidy, &T1, 1);
            }
        }
    }

    skip = 0;
    CALL(String_Freeze, &A);
    esi = A.ptr;
    for (;;) {
        CALL(String_Freeze, &A);
        end = A.ptr;
        if (end != 0) end = end + A.len;
        if (esi == end) break;
        if (skip) {
            skip = 0;
            esi++;
        } else {
            if (*esi == 0x2f) *esi = 0x5c;
            if ((GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags) + (uint32_t)*esi) & 4) != 0) skip = 1;
            esi++;
        }
    }

    out->alloc = A.alloc;
    CALL(String_Tidy, out, 0);
    CALL(String_AssignSub, out, &A, 0, String_NoPosition);
    if (A.ptr != 0) {
        uint8_t b = A.ptr[-1];
        if (b == 0 || b == 0xff) {
            CALL(Mem_Free, A.ptr - 1);
        } else {
            A.ptr[-1] = (uint8_t)(b - 1);
        }
    }
    return out;
}
