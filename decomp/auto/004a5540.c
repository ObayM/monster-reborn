#include "../types/file_finder.h"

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
