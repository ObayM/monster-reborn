#include "../decomp.h"

/* builds a "Mege/y/" + "list/" + name string, passes it to the handler at this+0x64, then fills in a time breakdown */
typedef struct {
    uint8_t alloc;      /* 0x00 */
    uint8_t pad[3];     /* 0x01 */
    char *ptr;          /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t res;       /* 0x0c */
} Str_47d360;
_Static_assert(offsetof(Str_47d360, ptr) == 4 && offsetof(Str_47d360, len) == 8, "Str_47d360");

GAME_FN(0x47d360, THISCALL, void, AlbumScrollBar_Load, (uint8_t *self, const char *name)) {
    Str_47d360 path = {0};
    uint32_t tail[4] = {0};
    uint32_t head[4] = {0};
    uint32_t file[4] = {0};
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t folder_len, name_len, new_len, i;
    const char *folder;

    path.alloc = (uint8_t)(uintptr_t)name;
    CALL(String_Tidy, &path, 0);

    folder_len = 0;
    folder = (const char *)STR(0x5ec6f8, "list/");
    while (folder[folder_len] != 0) folder_len++;
    if ((uint8_t)CALL(String_Reserve, &path, folder_len, 1)) {
        for (i = 0; i < folder_len; i++) path.ptr[i] = folder[i];
        path.len = folder_len;
        path.ptr[folder_len] = 0;
    }

    name_len = 0;
    while (name[name_len] != 0) name_len++;
    if (!(String_NoPosition - path.len > name_len)) {
        CALL(String_ThrowLengthError);
    }
    if (name_len != 0) {
        new_len = path.len + name_len;
        if ((uint8_t)CALL(String_Reserve, &path, new_len, 0)) {
            char *dst = path.ptr + path.len;
            for (i = 0; i < name_len; i++) dst[i] = name[i];
            CALL(String_SetLength, &path, new_len);
        }
    }

    {
        const char *text = path.ptr ? path.ptr : (const char *)ADDR(String_Empty);
        uint32_t tail_str = CALL(String_Construct, tail, text, frame + 0x58);
        uint32_t head_str = CALL(String_Construct, head, (const char *)STR(0x5eb5e0, "Mege/y/"), frame + 0x13);
        CALL(String_Concat, file, head_str, tail_str);
    }
    {
        uint32_t *vt = *(uint32_t **)(self + 0x64);
        CALL_THIS(vt[0], self + 0x64, file[0], file[1], file[2], file[3]);
    }
    CALL(String_Tidy, head, 1);
    CALL(String_Tidy, tail, 1);

    {
        uint8_t *entries = FIELD(uint8_t *, self, 0x6c);
        int32_t stamp = FIELD(int32_t, entries, 4);
        FIELD(int32_t, self, 0x60) = 0x13;
        FIELD(int32_t, self, 0x40) = stamp / 10000000;
        FIELD(uint8_t, self, 0x50) = 0;
        FIELD(int32_t, self, 0x44) = (stamp / 100000) % 100;
        FIELD(int32_t, self, 0x48) = (stamp / 1000) % 100;
        FIELD(int32_t, self, 0x4c) = stamp % 1000;
    }

    if (path.ptr != NULL) {
        char users = path.ptr[-1];
        if (users == 0 || users == (char)0xff) {
            CALL(Mem_Free, path.ptr - 1);
        } else {
            path.ptr[-1] = (char)(users - 1);
        }
    }
}
