/* Listing files in folders and .dat archives */
#include "../types/file_finder.h"

/* constructor: initialises a path/filter object whose embedded string (at +4) is set to "*.*" */
GAME_FN(0x4a5010, THISCALL, uint32_t, FileFinder_Construct, (FileFinder *self)) {
    String *pattern = &self->pattern;
    const char *src = (const char *)ADDR(FileFinder_AllFilesPattern);
    uint32_t len, i;

    pattern->alloc = 0;
    pattern->text = NULL;
    pattern->length = 0;
    pattern->room = 0;
    self->folder.alloc = 0;
    self->folder.text = NULL;
    self->folder.length = 0;
    self->folder.room = 0;
    self->archive_path.text = NULL;
    self->archive_path.alloc = 0;
    self->archive_path.length = 0;
    self->archive_path.room = 0;
    self->vtbl = ADDR(FileFinder_Vtable);
    self->find = 0xffffffff;
    self->archive = 0xffffffff;
    self->child = NULL;

    len = 0;
    while (src[len] != 0) len++;

    if (CALL_THIS(AT_String_MaxSize, pattern) < len) {
        CALL(String_ThrowLengthError);
    }

    /* std::string::assign: let go of the old text, grow the buffer if needed, then copy */
    {
        uint8_t *text = (uint8_t *)pattern->text;
        int copy = 1;
        int grow = 0;
        if (text == NULL || text[-1] == 0 || text[-1] == 0xff) {
            if (len == 0) {
                CALL(String_Tidy, pattern, 1);
                copy = 0;
            } else {
                uint32_t room = pattern->room;
                if (room > 0x1f || room < len) {
                    CALL(String_Tidy, pattern, 1);
                    grow = 1;
                }
            }
        } else {
            uint8_t users = text[-1];
            if (len == 0) {
                text[-1] = users - 1;
                CALL(String_Tidy, pattern, 0);
                copy = 0;
            } else {
                grow = 1;
            }
        }
        if (copy) {
            uint8_t *dst;
            if (grow) {
                CALL(String_Grow, pattern, len);
            }
            dst = (uint8_t *)pattern->text;
            for (i = 0; i < len; i++) {
                dst[i] = (uint8_t)src[i];
            }
            CALL(String_SetLength, pattern, len);
        }
    }

    self->recurse = 1;
    self->unknown_29 = 1;
    self->unknown_30 = 0;
    return (uint32_t)self;
}

GAME_DELETE(0x4a5140, FileFinder_Delete, FileFinder_Destruct)

/* release a ref-counted string buffer (count byte at ptr-1) */
static void StrRelease(uint32_t *field) {
    uint32_t text = field[0];
    if (text != 0) {
        uint8_t users = FIELD(uint8_t, (void *)text, -1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            FIELD(uint8_t, (void *)text, -1) = (uint8_t)(users - 1);
        }
    }
}

/* destructor: sets the vtable, closes any search still open, frees pattern, folder and archive path */
GAME_FN(0x4a5160, THISCALL, void, FileFinder_Destruct, (uint32_t *self)) {
    self[0] = ADDR(FileFinder_Vtable);
    CALL(FileFinder_Close, self);

    StrRelease(&self[0x11]);             /* archive_path */
    self[0x11] = 0;
    self[0x12] = 0;
    self[0x13] = 0;

    StrRelease(&self[6]);                /* folder */
    self[6] = 0;
    self[7] = 0;
    self[8] = 0;

    StrRelease(&self[2]);                /* pattern */
    self[2] = 0;
    self[3] = 0;
    self[4] = 0;
}

/* lets go of a string's text, the count of users is the byte in front of it */
static inline void DropText(uint8_t *text) {
    if (text != 0) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = users - 1;
    }
}

/* assigns the pattern from another string, sharing the source's text when it may be shared (std::string::assign) */
GAME_FN(0x4a5230, THISCALL, void, FileFinder_SetPattern, (FileFinder *self, String *string)) {
    uint32_t source = (uint32_t)string;
    String *pattern = &self->pattern;

    CALL(FileFinder_Close, self);

    uint32_t npos = String_NoPosition;
    uint32_t length = string->length;
    uint32_t count = length;
    if (npos < count)
        count = npos;

    if ((uint32_t)pattern == source) {
        /* assigning to itself only cuts the text down to count */
        if (pattern->length < count)
            CALL(String_ThrowOutOfRange);
        CALL(Str_Unshare, pattern);
        uint32_t tail = pattern->length - count;
        uint32_t drop = npos;
        if (tail < drop)
            drop = tail;
        if (drop != 0) {
            char *at = pattern->text + count;
            CALL(Mem_MoveBytes, at, at + drop, tail - drop);
            uint32_t keep = pattern->length - drop;
            if ((uint8_t)CALL(String_Reserve, pattern, keep, 0) != 0)
                CALL(String_SetLength, pattern, keep);
        }
        CALL(Str_Unshare, pattern);
        return;
    }

    if (count != 0 && count == length) {
        uint8_t *text = (uint8_t *)String_Text(string);
        if (text[-1] < 0xfe) {
            DropText((uint8_t *)pattern->text);
            String_Reset(pattern);
            text = (uint8_t *)String_Text(string);
            pattern->text = (char *)text;
            pattern->length = string->length;
            pattern->room = string->room;
            text[-1]++;
            return;
        }
    }

    if ((uint8_t)CALL(String_Reserve, pattern, count, 1) != 0) {
        const char *from = String_Text(string);
        char *to = pattern->text;
        for (uint32_t i = 0; i < count; i++)
            to[i] = from[i];
        pattern->length = count;
        pattern->text[count] = 0;
    }
}

/* Assigns the folder from the argument, then strips a trailing '/' or '\\' from it */
GAME_FN(0x4a5370, THISCALL, void, FileFinder_SetFolder, (FileFinder *self, String *path)) {
    String *folder = &self->folder;
    uint8_t c;

    CALL(String_AssignSub, folder, path, 0, String_NoPosition);
    if (folder->length == 0) return;

    /* make the buffer unshared and frozen, so the raw pointer to the text stays valid */
    uint8_t *text = (uint8_t *)folder->text;
    if (text != 0) {
        c = text[-1];
        if (c != 0 && c != 0xff) {
            CALL(String_Reserve, folder, folder->length, 0);
        }
    }
    text = (uint8_t *)folder->text;
    if (text != 0) text[-1] = 0xff;

    text = (uint8_t *)folder->text;
    uint8_t *last = (text != 0 ? text + folder->length : 0) - 1;
    c = *last;
    if (c != '/' && c != '\\') return;

    /* freeze again: the buffer may have moved, so turn the pointer into an offset afterwards */
    text = (uint8_t *)folder->text;
    if (text != 0) {
        c = text[-1];
        if (c != 0 && c != 0xff) {
            CALL(String_Reserve, folder, folder->length, 0);
        }
    }
    text = (uint8_t *)folder->text;
    if (text != 0) text[-1] = 0xff;

    uintptr_t pos = (uintptr_t)last;
    if (pos != 0) pos -= (uintptr_t)folder->text;
    if (folder->length < pos) CALL(String_ThrowOutOfRange);

    /* if the buffer is still shared, rebuild the string in its own buffer before cutting */
    uint8_t *old_text = (uint8_t *)folder->text;
    if (old_text != 0) {
        c = old_text[-1];
        if (c != 0 && c != 0xff) {
            uint32_t count = 0;
            CALL(String_Tidy, folder, 1);
            while (old_text[count] != 0) count++;
            CALL(String_AssignN, folder, old_text, count);
        }
    }

    if (folder->length == pos) return;

    text = (uint8_t *)folder->text;
    CALL(Mem_MoveBytes, text + pos, text + pos + 1, folder->length - 1 - pos);

    uint32_t new_length = folder->length - 1;
    if ((CALL(String_Reserve, folder, new_length, 0) & 0xff) == 0) return;
    folder->length = new_length;
    folder->text[new_length] = 0;
}

/* closes find handle, file handle, and deletes owned object */
GAME_FN(0x4a54b0, THISCALL, void, FileFinder_Close, (FileFinder *self)) {
    if (self->find != 0xffffffff) {
        WIN32(FindClose, self->find);
        self->find = 0xffffffff;
    }
    if (self->archive != 0xffffffff) {
        WIN32(CloseHandle, self->archive);
        self->archive = 0xffffffff;
    }
    if (self->child != NULL) {
        VCALL(self->child, 0, 1);
        self->child = NULL;
    }
}

/* probes whether a file can be opened for reading; falls back to a default path when the name is NULL */
GAME_FN(0x4a5500, STDCALL, uint32_t, File_CanOpen, (uint32_t *param)) {
    const char *filename = (const char *)param[1];

    if (filename == NULL) {
        filename = (const char *)ADDR(String_Empty);
    }
    uint32_t handle = WIN32(CreateFileA, filename, 0x80000000, 1, 0, 3, 0x80, 0);
    if (handle == 0xffffffff) {
        return 0xffffff00;
    }
    WIN32(CloseHandle, handle);
    return 1;
}

/* the buffer pointer read as a plain word */
#define TEXT_WORD(string) (*(uint32_t *)&(string)->text)
#define CLOSE_ARCHIVE(self)                      \
    do {                                         \
        WIN32(CloseHandle, (self)->archive);     \
        (self)->archive = 0xffffffff;            \
    } while (0)

static uint32_t text_length(const uint8_t *text) {
    uint32_t n = 0;
    while (text[n])
        n++;
    return n;
}

static void copy_bytes(uint8_t *to, const uint8_t *from, uint32_t count) {
    for (uint32_t i = 0; i < count; i++)
        to[i] = from[i];
}

static uint32_t text_or_empty(char *text) {
    return text ? (uint32_t)text : ADDR(String_Empty);
}

/* lets go of a temporary string's buffer, clear also empties the fields */
static void release_temp(String *temp, int clear) {
    uint32_t text = (uint32_t)temp->text;
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
    }
    if (clear) {
        temp->text = 0;
        temp->length = 0;
        temp->room = 0;
    }
}

/* std::string::assign(text, length), a macro so that it stays written out where it is used */
#define SET_TEXT(string, text, length)                                  \
    do {                                                                \
        if (CALL(String_Reserve, string, length, 1) & 0xff) {           \
            copy_bytes((uint8_t *)TEXT_WORD(string), text, length);     \
            CALL(String_SetLength, string, length);                     \
        }                                                               \
    } while (0)

/* std::string::erase(pos): cuts the name off from pos on */
static void erase_from(String *name, uint32_t pos) {
    uint32_t count = String_NoPosition;
    if (name->length < pos)
        CALL(String_ThrowOutOfRange);

    /* a shared buffer gets copied first */
    char *shared = name->text;
    if (shared != 0 && ((uint8_t *)shared)[-1] != 0 && ((uint8_t *)shared)[-1] != 0xff) {
        CALL(String_Tidy, name, 1);
        uint32_t length = text_length((const uint8_t *)shared);
        CALL(String_AssignN, name, shared, length);
    }

    uint32_t rest = name->length - pos;
    if (rest < count)
        count = rest;
    if (count != 0) {
        uint32_t text = (uint32_t)name->text;
        CALL(Mem_MoveBytes, text + pos, text + count + pos, name->length - count - pos);
        uint32_t length = name->length - count;
        if (CALL(String_Reserve, name, length, 0) & 0xff)
            CALL(String_SetLength, name, length);
    }
}

/* std::string::operator= */
static void assign_string(String *to, String *from) {
    uint32_t length = from->length;
    uint32_t npos = String_NoPosition;
    uint32_t count = length;
    if (npos < count)
        count = npos;

    if ((uint32_t)to == (uint32_t)from) {
        CALL(String_Erase, to, count, npos);
        CALL(String_Erase, to, 0, 0);
        return;
    }

    if (count != 0 && count == length) {
        uint8_t *text = (uint8_t *)text_or_empty(from->text);
        if (text[-1] < 0xfe) {
            /* the buffer can take one more user */
            CALL(String_Tidy, to, 1);
            text = (uint8_t *)text_or_empty(from->text);
            to->text = (char *)text;
            to->length = from->length;
            to->room = from->room;
            text[-1] = (uint8_t)(text[-1] + 1);
            return;
        }
    }
    if (CALL(String_Reserve, to, count, 1) & 0xff) {
        const uint8_t *source = (const uint8_t *)text_or_empty(from->text);
        copy_bytes((uint8_t *)TEXT_WORD(to), source, count);
        CALL(String_SetLength, to, count);
    }
}

/* Next matching file, going into folders and .dat archives. */
GAME_FN(0x4a5540, THISCALL, uint32_t, FileFinder_Next, (FileFinder *self, String *name)) {
    uint8_t record_plain[40];       /* a .dat entry of mode 0 */
    uint8_t record_long[44];        /* mode 1 */
    uint8_t record_swapped[268];    /* mode 2, the name has its nibbles swapped */
    uint8_t found[320];             /* WIN32_FIND_DATAA, the name is at 0x2c */
    uint8_t header[12];
    uint32_t got;
    String first, second, third;    /* temporaries */

top:
    {
        FileFinder *child = self->child;
        if (child != 0) {
            if (CALL(FileFinder_Next, child, name) == 0)
                return 0;
            child = self->child;
            if (child != 0) {
                VCALL(child, 0, 1);
                self->child = 0;
            }
        }
    }

    if (self->archive != 0xffffffff) {
        uint32_t left = self->entries_left;
        self->entries_left = left - 1;
        while (left != 0) {
            uint32_t mode = self->archive_mode;
            if (mode == 0) {
                if (WIN32(ReadFile, self->archive, record_plain, sizeof(record_plain), &got, 0) == 0) {
                    CLOSE_ARCHIVE(self);
                    goto top;
                }
                uint32_t length = text_length(record_plain);
                CALL(String_AssignN, name, record_plain, length);
            } else if (mode == 1) {
                if (WIN32(ReadFile, self->archive, record_long, sizeof(record_long), &got, 0) == 0) {
                    CLOSE_ARCHIVE(self);
                    goto top;
                }
                uint32_t length = text_length(record_long);
                CALL(String_AssignN, name, record_long, length);
            } else if (mode == 2) {
                if (WIN32(ReadFile, self->archive, record_swapped, sizeof(record_swapped), &got, 0) == 0) {
                    CLOSE_ARCHIVE(self);
                    goto top;
                }
                const uint8_t *text = (const uint8_t *)CALL(String_SwapNibbles, record_swapped);
                uint32_t length = text_length(text);
                SET_TEXT(name, text, length);
            }

            uint32_t pattern = text_or_empty(self->pattern.text);
            uint32_t text = text_or_empty(name->text);
            if (CALL(String_WildcardMatch, text, pattern) & 0xff) {
                uint32_t path = CALL(String_Concat, &first, &self->archive_path, name);
                CALL(String_AssignSub, name, path, 0, String_NoPosition);
                CALL(String_Tidy, &first, 1);
                if (!(CALL_THIS(AT_File_CanOpen, self, name) & 0xff))
                    return 0;
            }
            left = self->entries_left;
            self->entries_left = left - 1;
        }
        CLOSE_ARCHIVE(self);
    }

    uint32_t find = self->find;
    if (find == 0xffffffff) {
        String *search = (String *)CALL(String_ConcatCStr, &first, &self->folder, STR(0x5eca00, "\\*.*"));
        find = WIN32(FindFirstFileA, text_or_empty(search->text), found);
        self->find = find;
        CALL(String_Tidy, &first, 1);
        if (self->find == 0xffffffff)
            goto done;
    } else if (WIN32(FindNextFileA, find, found) == 0) {
        goto done;
    }
    {
        uint32_t length = text_length(found + 0x2c);
        SET_TEXT(name, found + 0x2c, length);
    }

    if (self->unknown_30 == 0 && (*(uint32_t *)found & 0x10)) {    /* a folder */
        uint32_t length = text_length((const uint8_t *)ADDR(Shared_CurrentDirName));
        if (CALL(String_CompareSub, name, 0, name->length, ADDR(Shared_CurrentDirName), length) == 0)
            goto top;
        length = text_length((const uint8_t *)STR(0x5ec9fc, ".."));
        if (CALL(String_CompareSub, name, 0, name->length, STR(0x5ec9fc, ".."), length) == 0)
            goto top;
        if (self->recurse == 0)
            goto top;

        uint32_t child = CALL(Mem_Alloc, 0x54);
        if (child != 0)
            child = CALL(FileFinder_Construct, child);
        self->child = (FileFinder *)child;
        ((FileFinder *)child)->recurse = self->recurse;
        self->child->unknown_29 = self->unknown_29;
        CALL(FileFinder_SetPattern, self->child, &self->pattern);
        uint32_t path = CALL(String_ConcatCStr, &first, &self->folder, ADDR(Path_Backslash));
        path = CALL(String_Concat, &second, path, name);
        CALL(FileFinder_SetFolder, self->child, path);
        CALL(String_Tidy, &second, 1);
        CALL(String_Tidy, &first, 1);
        goto top;
    }

    if ((int32_t)self->archive_mode >= 1 && self->recurse != 0) {
        if (CALL(String_WildcardMatch, text_or_empty(name->text), STR(0x5ec9f4, "*.dat")) & 0xff) {
            uint32_t path = CALL(String_ConcatCStr, &first, &self->folder, ADDR(Path_Backslash));
            String *full = (String *)CALL(String_Concat, &second, path, name);
            self->archive = WIN32(CreateFileA, text_or_empty(full->text), 0x80000000, 1, 0, 3, 0x80, 0);
            CALL(String_Tidy, &second, 1);
            CALL(String_Tidy, &first, 1);
        }
    }

    if (self->archive != 0xffffffff) {
        header[8] = 0;
        if (WIN32(ReadFile, self->archive, header, 8, &got, 0) == 0) {
            CLOSE_ARCHIVE(self);
        } else {
            const uint8_t *a = header;
            const uint8_t *b = (const uint8_t *)STR(0x5ec9e8, "KCEJYUGI");
            int different = 0;    /* strcmp written out */
            for (;;) {
                if (*a != *b) {
                    different = 1;
                    break;
                }
                if (*a == 0)
                    break;
                a++;
                b++;
            }
            if (!different) {
                self->archive_mode = 2;
                if (WIN32(ReadFile, self->archive, &self->entries_left, 4, &got, 0) != 0) {
                    /* the archive's folder is its own path without the extension */
                    char dot = '.';
                    uint32_t pos = CALL(String_RFind, name, &dot, String_NoPosition, 1);
                    erase_from(name, pos);
                    uint32_t path = CALL(String_ConcatCStr, &first, &self->folder, ADDR(Path_Backslash));
                    path = CALL(String_Concat, &second, path, name);
                    path = CALL(String_ConcatCStr, &third, path, ADDR(Path_Backslash));
                    CALL(String_AssignSub, &self->archive_path, path, 0, String_NoPosition);
                    release_temp(&third, 1);
                    release_temp(&second, 1);
                    release_temp(&first, 1);
                    goto top;
                }
            }
            CLOSE_ARCHIVE(self);
        }
    }

    {
        uint32_t pattern = text_or_empty(self->pattern.text);
        uint32_t text = text_or_empty(name->text);
        if (!(CALL(String_WildcardMatch, text, pattern) & 0xff))
            goto top;
    }

    {
        uint32_t path = CALL(String_ConcatCStr, &first, &self->folder, ADDR(Path_Backslash));
        path = CALL(String_Concat, &second, path, name);
        assign_string(name, (String *)path);
    }
    release_temp(&second, 1);
    release_temp(&first, 0);
    *((uint8_t *)self + 0x31) = (uint8_t)((*(uint32_t *)found >> 4) & 1);    /* found a folder */
    return 0;

done:
    CALL(FileFinder_Close, self);
    return 1;
}

/* swaps the high and low nibbles of every byte of a NUL-terminated string in place; returns the string */
GAME_FN(0x4a5ea0, CDECLCALL, uint8_t *, String_SwapNibbles, (uint8_t *s)) {
    for (uint8_t *p = s; *p != 0; p++)
        *p = (uint8_t)((*p >> 4) | (*p << 4));
    return s;
}

/* wildcard string match where '*' and '?' are honoured in both strings, case-insensitive via Crt_ToUpper */
GAME_FN(0x4a5ed0, CDECLCALL, uint8_t, String_WildcardMatch, (const char *a, const char *b)) {
    for (;;) {
        if (*a == '*') {
            a++;
            if ((uint8_t)CALL(String_WildcardMatch, a, b)) return 1;
            while (*b != 0) {
                b++;
                if ((uint8_t)CALL(String_WildcardMatch, a, b)) return 1;
            }
            return 0;
        }
        if (*b == '*') {
            b++;
            if ((uint8_t)CALL(String_WildcardMatch, a, b)) return 1;
            while (*a != 0) {
                a++;
                if ((uint8_t)CALL(String_WildcardMatch, a, b)) return 1;
            }
            return 0;
        }
        uint32_t upper_a = CALL(Crt_ToUpper, (int32_t)*a);
        uint32_t upper_b = CALL(Crt_ToUpper, (int32_t)*b);
        if (upper_a != upper_b && *a != '?' && *b != '?') return 0;
        if (*a == 0 || *b == 0) return *a == *b;
        a++;
        b++;
    }
}
