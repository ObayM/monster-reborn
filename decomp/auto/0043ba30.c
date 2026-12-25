#include "../types/duel_list.h"

/* clears a stack string completely, including the allocator byte's padding */
static void String_Clear(String *s) {
    s->alloc = 0;
    ((uint8_t *)s)[1] = 0;
    ((uint8_t *)s)[2] = 0;
    ((uint8_t *)s)[3] = 0;
    String_Reset(s);
}

static uint32_t Text_Length(const char *text) {
    uint32_t count = 0;
    while (text[count] != 0) count++;
    return count;
}

static void Copy_Chars(char *dst, const char *src, uint32_t count) {
    while (count != 0) {
        *dst++ = *src++;
        count--;
    }
}

/* builds the duel/list path, passes it to the pictures layout, and unpacks the bar's sizes */
GAME_FN(0x43ba30, THISCALL, uint32_t, ScrollBar_LoadLayout,
        (ScrollBar *self, const char *name, uint32_t style)) {
    String path;
    String literal_copy;
    String path_copy;
    uint32_t joined[4] = {0, 0, 0, 0};

    String_Clear(&path);
    String_Clear(&literal_copy);
    String_Clear(&path_copy);

    path.alloc = (uint8_t)(uint32_t)name;
    CALL(String_Tidy, &path, 0);

    const char *prefix = (const char *)STR(0x5eb9f4, "duel/list/");
    uint32_t prefix_len = Text_Length(prefix);
    if ((CALL(String_Reserve, &path, prefix_len, 1) & 0xff) != 0) {
        char *text = path.text;
        Copy_Chars(text, prefix, prefix_len);
        path.length = prefix_len;
        text[prefix_len] = 0;
    }

    uint32_t name_len = Text_Length(name);
    if (String_NoPosition - path.length <= name_len) {
        CALL(String_ThrowLengthError);
    }

    if (name_len != 0) {
        uint32_t new_length = path.length + name_len;
        if ((CALL(String_Reserve, &path, new_length, 0) & 0xff) != 0) {
            char *text = path.text;
            Copy_Chars(text + path.length, name, name_len);
            CALL(String_SetLength, &path, new_length);
        }
    }

    const char *source = path.text;
    if (source == NULL) {
        source = (const char *)ADDR(String_Empty);
    }

    /* MSVC's empty allocator bytes, one slot per temporary string */
    uint32_t path_arg = CALL(String_Construct, &path_copy, source,
                             (uint8_t *)guest_frame() + 0x58);
    uint32_t literal_arg = CALL(String_Construct, &literal_copy,
                                (const char *)STR(0x5eb5e0, "Mege/y/"),
                                (uint8_t *)guest_frame() + 0x13);
    CALL(String_Concat, joined, literal_arg, path_arg);

    VCALL(&self->pictures, 0, joined[0], joined[1], joined[2], joined[3]);

    CALL(String_Tidy, &literal_copy, 1);
    CALL(String_Tidy, &path_copy, 1);

    self->style = style;

    uint32_t size_data = FIELD(uint32_t, self, 0x6c);
    int32_t sizes = FIELD(int32_t, size_data, 4);

    self->unknown_60 = 5;
    FIELD(uint8_t, self, 0x50) = 1;

    self->height = sizes / 10000000;
    self->arrow_width = (sizes / 100000) % 100;
    self->knob_width = (sizes / 1000) % 100;
    self->track_width = sizes % 1000;

    char *text = path.text;
    if (text == NULL) {
        return 0;
    }

    uint8_t *users = (uint8_t *)text - 1;
    uint8_t count = *users;
    if (count == 0 || count == 0xff) {
        return CALL(Mem_Free, users);
    }

    *users = (uint8_t)(count - 1);
    return (uint32_t)text;
}
