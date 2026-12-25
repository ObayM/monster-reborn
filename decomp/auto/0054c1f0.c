#include "../types/movie.h"

/* a virtual function of a COM object */
static uint32_t ComMethod(uint32_t object, uint32_t slot) {
    return FIELD(uint32_t, FIELD(uint32_t, object, 0), slot);
}

static void ReleaseText(char *text) {
    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
}

/* Opens a movie: closes any open one, normalizes the file name into the wide path of the object and opens its streams. */
GAME_FN(0x54c1f0, THISCALL, uint32_t, Movie_Open, (Movie *self, const char *file_name)) {
    String path = {0};
    String name = {0};
    String temp = {0};
    uint8_t ansi_path[0x104];
    uint16_t wide_path[0x104];
    uint32_t audio;
    String *wide = (String *)self->path;   /* a std::wstring, laid out like a String */

    if (file_name == NULL)
        return 0xffffffff;
    VCALL(self, MOVIE_CLOSE);

    name.alloc = ORIG_STACK(uint8_t, 0x13);
    CALL(String_Tidy, &name, 0);
    path.alloc = ORIG_STACK(uint8_t, 0x13);
    CALL(String_Tidy, &path, 0);
    uint32_t name_length = 0;
    while (file_name[name_length] != '\0')
        name_length++;
    CALL(String_AssignN, &name, file_name, name_length);
    uint32_t normalized = CALL(Path_Normalize, &temp, &name);
    CALL(String_AssignSub, &path, normalized, 0, String_NoPosition);
    CALL(String_Tidy, &temp, 1);

    for (uint32_t i = 0; i < 0x104; i++)
        ((volatile uint8_t *)ansi_path)[i] = 0;
    const char *path_chars = path.text;
    if (path_chars == NULL)
        path_chars = (const char *)ADDR(String_Empty);
    WIN32(lstrcpyA, ansi_path, path_chars);
    for (uint32_t i = 0; i < 0x104; i++)
        wide_path[i] = 0;
    WIN32(MultiByteToWideChar, 0, 0, ansi_path, 0xffffffff, wide_path, 0x104);

    /* drop up to limit characters of the old path, then assign the new one */
    uint32_t limit = Movie_DefaultUseLimit;
    CALL(WideString_Unshare, wide);
    uint32_t old_length = wide->length;
    uint32_t count = old_length < limit ? old_length : limit;
    if (count != 0) {
        uint32_t chars = (uint32_t)wide->text;
        CALL(WideString_MoveChars, chars, chars + count * 2, old_length - count);
        uint32_t new_length = wide->length - count;
        if ((uint8_t)CALL(WideString_Reserve, wide, new_length, 0) != 0) {
            uint16_t *new_chars = (uint16_t *)wide->text;
            wide->length = new_length;
            new_chars[new_length] = 0;
        }
    }
    uint32_t wide_length = CALL(WideStr_Len, wide_path);
    CALL(WideString_Assign, wide, wide_path, wide_length);
    CALL(Movie_InitStream, self);

    if (FIELD(uint8_t, self, 0x179) == 0 || self->mm_stream == 0) {
        CALL(String_Tidy, &path, 1);
        CALL(String_Tidy, &name, 1);
        return 0xffffffff;
    }
    CALL(Movie_AddStreams, self);

    uint32_t wide_chars = (uint32_t)wide->text;
    if (wide_chars == 0)
        wide_chars = ADDR(Movie_DefaultWideString);   /* an empty wide text */
    uint32_t stream = self->mm_stream;
    if (CALL_STD(ComMethod(stream, 0x40), stream, wide_chars, 0) != 0) {
        VCALL(self, MOVIE_CLOSE);
        ReleaseText(path.text);
        char *name_text = name.text;
        String_Reset(&path);
        ReleaseText(name_text);
        return 0xffffffff;
    }
    CALL(Movie_CreateFrame, self);

    audio = ORIG_STACK(uint32_t, 0x24);
    stream = self->mm_stream;
    CALL_STD(ComMethod(stream, 0x34), stream, &audio);
    uint32_t filter = audio;
    CALL_STD(ComMethod(filter, 0x00), filter, 0x5deae0, &self->audio);
    if (self->audio != 0)
        self->has_audio = 1;
    else
        self->has_audio = 0;
    CALL_STD(ComMethod(filter, 0x08), filter);

    self->opened = 1;
    ReleaseText(path.text);
    char *name_text = name.text;
    String_Reset(&path);
    ReleaseText(name_text);
    return 0;
}
