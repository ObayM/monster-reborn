#include "../types/movie.h"

/* a std::string written out by hand: the shared byte in front, then text, length and room */
typedef struct RefStrObj {
    uint8_t alloc;          /* 0x00 */
    uint8_t pad[3];         /* 0x01 */
    char *text;             /* 0x04 */
    uint32_t length;        /* 0x08 */
    uint32_t room;          /* 0x0c */
} RefStrObj;
_Static_assert(offsetof(RefStrObj, alloc) == 0 && offsetof(RefStrObj, text) == 4 &&
               offsetof(RefStrObj, length) == 8 && offsetof(RefStrObj, room) == 0xc &&
               sizeof(RefStrObj) == 16, "RefStrObj");

/* lets go of a string's text */
static void ReleaseSharedText_54c1f0(char *text) {
    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
}

/* Opens a movie: closes any open one, normalizes the file name into the wide path on the object and opens its streams. */
GAME_FN(0x54c1f0, THISCALL, uint32_t, Movie_Open, (uint8_t *self, const char *file_name)) {
    RefStrObj path_str = {0, {0, 0, 0}, 0, 0, 0};
    RefStrObj name_str = {0, {0, 0, 0}, 0, 0, 0};
    RefStrObj temp_str = {0, {0, 0, 0}, 0, 0, 0};
    uint8_t ansi_path[0x104];
    uint16_t wide_path[0x104];
    uint32_t audio_iface;

    if (file_name == NULL) {
        return 0xffffffff;
    }

    VCALL(self, MOVIE_CLOSE);

    name_str.alloc = ORIG_STACK(uint8_t, 0x13);
    CALL(String_Tidy, &name_str, 0);

    path_str.alloc = ORIG_STACK(uint8_t, 0x13);
    CALL(String_Tidy, &path_str, 0);

    uint32_t name_length = 0;
    while (file_name[name_length] != '\0') {
        ++name_length;
    }
    CALL(String_AssignN, &name_str, file_name, name_length);

    uint32_t normalized = CALL(Path_Normalize, &temp_str, &name_str);
    CALL(String_AssignSub, &path_str, normalized, 0, String_NoPosition);
    CALL(String_Tidy, &temp_str, 1);

    for (uint32_t i = 0; i < 0x104; ++i) {
        ((volatile uint8_t *)ansi_path)[i] = 0;
    }

    const char *path_chars = path_str.text;
    if (path_chars == NULL) {
        path_chars = (const char *)ADDR(String_Empty);
    }
    WIN32(lstrcpyA, ansi_path, path_chars);

    for (uint32_t i = 0; i < 0x104; ++i) {
        wide_path[i] = 0;
    }
    WIN32(MultiByteToWideChar, 0, 0, ansi_path, 0xffffffff, wide_path, 0x104);

    /* the wide path on the object, laid out like a String after a shared-refcount byte */
    uint32_t limit = Movie_DefaultUseLimit;
    CALL(WideString_Unshare, self + 0x160);

    uint32_t old_length = FIELD(uint32_t, self, 0x168);
    uint32_t count = (old_length < limit) ? old_length : limit;
    if (count != 0) {
        uint32_t old_chars = FIELD(uint32_t, self, 0x164);
        uint32_t remain = old_length - count;
        CALL(WideString_MoveChars, old_chars, old_chars + count * 2, remain);

        uint32_t new_length = FIELD(uint32_t, self, 0x168) - count;
        if ((uint8_t)CALL(WideString_Reserve, self + 0x160, new_length, 0) != 0) {
            uint32_t new_chars = FIELD(uint32_t, self, 0x164);
            FIELD(uint32_t, self, 0x168) = new_length;
            *(uint16_t *)(uintptr_t)(new_chars + new_length * 2) = 0;
        }
    }

    uint32_t wide_length = CALL(WideStr_Len, wide_path);
    CALL(WideString_Assign, self + 0x160, wide_path, wide_length);
    CALL(Movie_InitStream, self);

    if (FIELD(uint8_t, self, 0x179) == 0 || FIELD(uint32_t, self, 0x1a8) == 0) {
        CALL(String_Tidy, &path_str, 1);
        CALL(String_Tidy, &name_str, 1);
        return 0xffffffff;
    }

    CALL(Movie_AddStreams, self);

    uint32_t wide_chars = FIELD(uint32_t, self, 0x164);
    if (wide_chars == 0) {
        wide_chars = ADDR(Movie_DefaultWideString);
    }

    uint32_t stream = FIELD(uint32_t, self, 0x1a8);
    uint32_t stream_vtbl = *(uint32_t *)(uintptr_t)stream;
    uint32_t open_result = CALL_STD(*(uint32_t *)(uintptr_t)(stream_vtbl + 0x40), stream, wide_chars, 0);

    if (open_result != 0) {
        VCALL(self, MOVIE_CLOSE);

        char *path_text = path_str.text;
        ReleaseSharedText_54c1f0(path_text);

        char *name_text = name_str.text;
        path_str.text = NULL;
        path_str.length = 0;
        path_str.room = 0;
        ReleaseSharedText_54c1f0(name_text);
        return 0xffffffff;
    }

    CALL(Movie_CreateFrame, self);

    audio_iface = ORIG_STACK(uint32_t, 0x24);
    stream = FIELD(uint32_t, self, 0x1a8);
    stream_vtbl = *(uint32_t *)(uintptr_t)stream;
    CALL_STD(*(uint32_t *)(uintptr_t)(stream_vtbl + 0x34), stream, &audio_iface);

    uint32_t audio = audio_iface;
    uint32_t audio_vtbl = *(uint32_t *)(uintptr_t)audio;
    CALL_STD(*(uint32_t *)(uintptr_t)audio_vtbl, audio, 0x5deae0, self + 0x1bc);

    if (FIELD(uint32_t, self, 0x1bc) != 0) {
        FIELD(uint8_t, self, 0x195) = 1;
    } else {
        FIELD(uint8_t, self, 0x195) = 0;
    }

    audio_vtbl = *(uint32_t *)(uintptr_t)audio;
    CALL_STD(*(uint32_t *)(uintptr_t)(audio_vtbl + 8), audio);

    char *path_text = path_str.text;
    FIELD(uint8_t, self, 0x12d) = 1;
    ReleaseSharedText_54c1f0(path_text);

    char *name_text = name_str.text;
    path_str.text = NULL;
    path_str.length = 0;
    path_str.room = 0;
    ReleaseSharedText_54c1f0(name_text);

    return 0;
}
