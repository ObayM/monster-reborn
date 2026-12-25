#include "../types/font.h"

/* Reads the next letter or picture and gives its size, 1 to 3 for a tag or the end, -1 if it fails. */
GAME_FN(0x563cc0, THISCALL, int32_t, Text_MeasureNext, (uint8_t *self, void *rect)) {
    String face_name = {0};
    String at_name = {0};
    Font font = {0};
    uint32_t height = 0, width = 0;
    uint32_t result, neg_index, entry_addr, styled_addr, text_ptr, length, i;
    uint32_t bottom, right;
    uint8_t *list, *styled, *dst, *start, *entry;
    uint8_t refcount;
    int32_t avail;
    int need_at;

    FIELD(uint8_t, self, 0x4) = 0;

    result = CALL(TextParser_NextToken, self, self + 0x37c);
    if (result != 0) {
        return (int32_t)result;
    }

    neg_index = 0xffffffffu - FIELD(uint32_t, self, 0x37c);
    avail = (int32_t)neg_index;

    if (avail >= 0) {
        list = (uint8_t *)(uint32_t)FIELD(uint32_t, self, 0x390);
        if (FIELD(int32_t, list, 0x20) > avail) {
            entry_addr = FIELD(uint32_t, list, 0x8) + (uint32_t)avail * 20u;
            entry = (uint8_t *)CALL(Array_GetElem, entry_addr, 0);

            bottom = FIELD(uint32_t, entry, 0x10) - FIELD(uint32_t, entry, 0x8);
            right = FIELD(uint32_t, entry, 0xc) - FIELD(uint32_t, entry, 0x4) + 2u;

            WIN32(SetRect, rect, 0, 0, right, bottom);
            FIELD(uint8_t, self, 0x4) = 1;
            return 0;
        }
        return -1;
    }

    CALL(Font_Construct, &font);
    CALL(Text_ApplyStyle, self, &font, self + 0x7c, self + 0x37c);

    styled_addr = (uint32_t)font.face.text;
    if (styled_addr == 0) {
        styled_addr = ADDR(String_Empty);
    }
    styled = (uint8_t *)(uint32_t)styled_addr;

    refcount = ORIG_STACK(uint8_t, 0xf); /* the empty allocator's byte, whatever was on the stack */
    face_name.alloc = refcount;
    CALL(String_Tidy, &face_name, 0);

    length = 0;
    while (styled[length] != 0) {
        length++;
    }

    result = CALL(String_Reserve, &face_name, length, 1);
    if ((result & 0xff) != 0) {
        dst = (uint8_t *)(uint32_t)face_name.text;
        for (i = 0; i < length; i++) {
            dst[i] = styled[i];
        }
        face_name.length = length;
        dst[length] = 0;
    }

    if (FIELD(uint8_t, self, 0x3b0) != 0) {
        need_at = 1;
        if (face_name.length != 0) {
            start = (uint8_t *)(uint32_t)face_name.text;
            if (start == 0) {
                start = (uint8_t *)ADDR(String_Empty);
            }
            if (*start == 0x40) {
                need_at = 0;
            }
        }
        if (need_at) {
            result = CALL(String_Prepend, &at_name, 0x40, &face_name);
            CALL(Font_SetFace, &font, result);

            text_ptr = (uint32_t)at_name.text;
            if (text_ptr != 0) {
                refcount = *(uint8_t *)(text_ptr - 1u);
                if (refcount != 0 && refcount != 0xff) {
                    *(uint8_t *)(text_ptr - 1u) = (uint8_t)(refcount - 1);
                } else {
                    CALL(Mem_Free, text_ptr - 1u);
                }
            }
            at_name.text = 0;
            at_name.length = 0;
            at_name.room = 0;
        }
    }

    result = CALL(Font_Measure, &font, &width, &height);
    if (result == 0) {
        WIN32(SetRect, rect, 0, 0, width, height);
        CALL(Font_SetFace, &font, &face_name);

        text_ptr = (uint32_t)face_name.text;
        if (text_ptr != 0) {
            refcount = *(uint8_t *)(text_ptr - 1u);
            if (refcount != 0 && refcount != 0xff) {
                *(uint8_t *)(text_ptr - 1u) = (uint8_t)(refcount - 1);
            } else {
                CALL(Mem_Free, text_ptr - 1u);
            }
        }
        face_name.text = 0;
        face_name.length = 0;
        face_name.room = 0;

        CALL(Font_Destruct, &font);
        return 0;
    }

    text_ptr = (uint32_t)face_name.text;
    if (text_ptr != 0) {
        refcount = *(uint8_t *)(text_ptr - 1u);
        if (refcount != 0 && refcount != 0xff) {
            *(uint8_t *)(text_ptr - 1u) = (uint8_t)(refcount - 1);
        } else {
            CALL(Mem_Free, text_ptr - 1u);
        }
    }
    face_name.text = 0;
    face_name.length = 0;
    face_name.room = 0;

    CALL(Font_Destruct, &font);
    return -1;
}
