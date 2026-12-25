#include "../types/font.h"
#include "../pictures.h"
#include "../types/text_layout.h"

/* lets go of a string's text and empties it */
#define RELEASE(string) \
    do { \
        uint32_t text_ptr = (uint32_t)(string).text; \
        if (text_ptr != 0) { \
            uint8_t users = *(uint8_t *)(text_ptr - 1); \
            if (users != 0 && users != 0xff) \
                *(uint8_t *)(text_ptr - 1) = users - 1; \
            else \
                CALL(Mem_Free, text_ptr - 1); \
        } \
        String_Reset(&(string)); \
    } while (0)

/* Reads the next letter or picture and gives its size, 1 to 3 for a tag or the end, -1 if it fails. */
GAME_FN(0x563cc0, THISCALL, int32_t, Text_MeasureNext, (uint8_t *self, void *rect)) {
    TextLayout *layout = (TextLayout *)self;
    String face_name = {0};
    String at_name = {0};
    Font font = {0};
    uint32_t height = 0, width = 0;

    layout->unknown_04[0] = 0;
    uint32_t result = CALL(TextParser_NextToken, self, layout->unknown_37c);
    if (result != 0)
        return result;

    /* a negative token is a picture, -1 the first one */
    int32_t picture_index = -1 - FIELD(uint32_t, layout->unknown_37c, 0);
    if (picture_index >= 0) {
        uint8_t *pictures = (uint8_t *)layout->object.obj;
        if (FIELD(int32_t, pictures, 0x20) <= picture_index)
            return -1;
        uint8_t *picture = (uint8_t *)CALL(Array_GetElem, FIELD(uint32_t, pictures, 0x8) + picture_index * 20, 0);
        uint32_t bottom = FIELD(uint32_t, picture, 0x10) - FIELD(uint32_t, picture, 0x8);
        uint32_t right = FIELD(uint32_t, picture, 0xc) - FIELD(uint32_t, picture, 0x4) + 2;
        WIN32(SetRect, rect, 0, 0, right, bottom);
        layout->unknown_04[0] = 1;
        return 0;
    }

    CALL(Font_Construct, &font);
    CALL(Text_ApplyStyle, self, &font, &layout->current, layout->unknown_37c);

    const char *letter = String_Text(&font.face);
    face_name.alloc = ORIG_STACK(uint8_t, 0xf); /* the empty allocator's byte, whatever was on the stack */
    CALL(String_Tidy, &face_name, 0);

    uint32_t length = 0;
    while (letter[length] != 0)
        length++;

    if ((CALL(String_Reserve, &face_name, length, 1) & 0xff) != 0) {
        char *out = face_name.text;
        for (uint32_t i = 0; i < length; i++)
            out[i] = letter[i];
        face_name.length = length;
        out[length] = 0;
    }

    /* vertical text is measured with the @ version of the face */
    if (layout->vertical != 0 && (face_name.length == 0 || *String_Text(&face_name) != '@')) {
        CALL(Font_SetFace, &font, CALL(String_Prepend, &at_name, '@', &face_name));
        RELEASE(at_name);
    }

    if (CALL(Font_Measure, &font, &width, &height) != 0) {
        RELEASE(face_name);
        CALL(Font_Destruct, &font);
        return -1;
    }

    WIN32(SetRect, rect, 0, 0, width, height);
    CALL(Font_SetFace, &font, &face_name);
    RELEASE(face_name);
    CALL(Font_Destruct, &font);
    return 0;
}
