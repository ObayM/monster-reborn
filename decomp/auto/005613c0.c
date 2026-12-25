#include "../decomp.h"

/* Draws the text downward, adding a leading '@' to the font face unless it already has one */
typedef struct StrObj {
    uint8_t alloc;     /* 0x00 */
    char *ptr;         /* 0x04 */
    uint32_t len;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
} StrObj;
_Static_assert(offsetof(StrObj, ptr) == 4 && offsetof(StrObj, len) == 8 && offsetof(StrObj, cap) == 0xc, "StrObj");

static void StrObj_Release_5613c0(char *text) {
    if (text != 0) {
        uint8_t *header = (uint8_t *)text - 1;
        uint8_t users = *header;
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, header);
        } else {
            *header = (uint8_t)(users - 1);
        }
    }
}

GAME_FN(0x5613c0, THISCALL, uint32_t, TextImage_Draw4x, (uint8_t *self)) {
    char *src;
    StrObj face, marked_face;
    uint32_t len, ok, face_len, marked, res;
    int already_marked;

    if (FIELD(uint8_t, self, 0x60) == 0)
        return CALL(TextImage_DrawAcross4x, self);

    src = (char *)FIELD(uint32_t, self, 0x38);
    if (src == 0)
        src = (char *)ADDR(String_Empty);

    face.alloc = ORIG_STACK(uint8_t, 0xb);
    CALL(String_Tidy, &face, 0);

    len = 0;
    while (src[len] != '\0')
        len++;

    ok = CALL(String_Reserve, &face, len, 1);
    if ((ok & 0xff) != 0) {
        char *dst = face.ptr;
        uint32_t i;
        for (i = 0; i < len; i++)
            dst[i] = src[i];
        face.len = len;
        dst[len] = '\0';
    }

    face_len = face.len;
    already_marked = 0;
    if (face_len != 0) {
        uint8_t *text = (uint8_t *)face.ptr;
        if (text == 0)
            text = (uint8_t *)ADDR(String_Empty);
        if (*text == '@')
            already_marked = 1;
    }

    if (!already_marked) {
        marked = CALL(String_Prepend, &marked_face, '@', &face);
        CALL(Font_SetFace, self + 0xc, marked);
        StrObj_Release_5613c0(marked_face.ptr);
    }

    res = CALL(TextImage_DrawDown4x, self);
    CALL(Font_SetFace, self + 0xc, &face);
    StrObj_Release_5613c0(face.ptr);
    return res;
}
