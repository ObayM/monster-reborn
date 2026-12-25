#include "../types/font.h"
#include "../types/text_input.h"

/* Sets the input text and rebuilds the cursor position of every character. */
GAME_FN(0x44e420, THISCALL, void, TextInput_SetText, (TextInput *self, String *arg)) {
    uint8_t *empty = (uint8_t *)&String_Empty;

    uint32_t face_id = CALL(Language_AdjustId, 0);
    CALL(Font_SetFaceByIndex, self->font, face_id);
    CALL(Font_SetHeight, (Font *)self->font, 0xe);
    CALL(Font_SetShadowColor, (Font *)self->font, 0xffffffff);
    CALL(Font_SetColor, (Font *)self->font, self->color);

    /* These strings start with stack contents the function never initialized, including the first word's padding. */
    String s1;
    FIELD(uint32_t, &s1, 0) = ORIG_STACK(uint32_t, 0x2c);
    s1.text = (char *)(uintptr_t)ORIG_STACK(uint32_t, 0x30);
    s1.length = ORIG_STACK(uint32_t, 0x34);
    s1.room = ORIG_STACK(uint32_t, 0x38);
    s1.alloc = (uint8_t)(uintptr_t)arg;

    String s2;
    FIELD(uint32_t, &s2, 0) = ORIG_STACK(uint32_t, 0x3c);
    s2.text = (char *)(uintptr_t)ORIG_STACK(uint32_t, 0x40);
    s2.length = ORIG_STACK(uint32_t, 0x44);
    s2.room = ORIG_STACK(uint32_t, 0x48);

    uint32_t measure_width = ORIG_STACK(uint32_t, 0x20);
    uint32_t measure_height = ORIG_STACK(uint32_t, 0x28);
    uint32_t append_char = ORIG_STACK(uint32_t, 0x1c);

    CALL(String_Tidy, &s1, 0);
    CALL(Vector_EraseTail32, &self->cursor_x, self->cursor_x.first, self->cursor_x.last);

    uint32_t index = 0;
    CALL(Vector_InsertN32, &self->cursor_x, self->cursor_x.last, 1, &index);
    index = 0;

    uint32_t length = arg->length;
    if ((int32_t)length > 0) {
        do {
            uint8_t *src;
            if (length < index || arg->text == NULL) {
                src = empty;
            } else {
                CALL(String_Freeze, arg);
                src = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)arg->text + index);
            }

            append_char = (append_char & 0xffffff00) | (uint32_t)*src;
            CALL(String_AppendFill, &s1, 1, append_char);

            uint8_t *built = s1.text ? (uint8_t *)s1.text : empty;

            s2.alloc = (uint8_t)(uintptr_t)arg;
            CALL(String_Tidy, &s2, 0);

            uint32_t built_len = 0;
            while (built[built_len] != 0) {
                built_len++;
            }

            uint32_t reserved = CALL(String_Reserve, &s2, built_len, 1);
            if ((reserved & 0xff) != 0) {
                uint8_t *dst = (uint8_t *)s2.text;
                uint32_t dwords = built_len >> 2;
                uint32_t i = 0;
                for (; i < dwords; i++) {
                    ((uint32_t *)dst)[i] = ((uint32_t *)built)[i];
                }
                i <<= 2;
                while (i < built_len) {
                    dst[i] = built[i];
                    i++;
                }
                CALL(String_SetLength, &s2, built_len);
            }

            CALL(String_Assign, self->font, &s2);
            CALL(String_Tidy, &s2, 1);
            CALL(Font_Measure, (Font *)self->font, &measure_width, &measure_height);

            uint32_t scan_len = s1.length;
            uint8_t *scan = (uint8_t *)s1.text;
            uint32_t scan_index = 0;
            uint32_t words = 0;
            uint8_t in_space = 0;

            while ((int32_t)scan_index < (int32_t)scan_len) {
                uint8_t *p;

                if (in_space) {
                    if (scan_len < scan_index || scan == NULL) {
                        p = empty;
                    } else {
                        uint8_t prev = scan[-1];
                        if (prev != 0 && prev != 0xff) {
                            CALL(String_Reserve, &s1, scan_len, 0);
                            scan_len = s1.length;
                            scan = (uint8_t *)s1.text;
                        }
                        if (scan != NULL) {
                            scan[-1] = 0xff;
                            scan_len = s1.length;
                            scan = (uint8_t *)s1.text;
                        }
                        p = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)scan + scan_index);
                    }

                    if (*p != 0x20) {
                        words++;
                        in_space = 0;
                    }
                } else {
                    if (scan_len < scan_index || scan == NULL) {
                        p = empty;
                    } else {
                        CALL(String_Freeze, &s1);
                        scan = (uint8_t *)s1.text;
                        scan_len = s1.length;
                        p = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)scan + scan_index);
                    }

                    if (*p == 0x20) {
                        in_space = 1;
                    }
                }

                scan_index++;
            }

            uint32_t position = measure_width - words - 5;
            CALL(Vector_InsertN32, &self->cursor_x, self->cursor_x.last, 1, &position);

            index++;
            length = arg->length;
        } while ((int32_t)index < (int32_t)length);
    }

    CALL(String_AssignSub, &self->text, arg, 0, String_NoPosition);
    CALL(String_Assign, self->font, arg);
    CALL(TextSprite_Draw, self->sprite);

    if (s1.text != NULL) {
        uint8_t users = ((uint8_t *)s1.text)[-1];
        if (users != 0 && users != 0xff) {
            ((uint8_t *)s1.text)[-1] = (uint8_t)(users - 1);
            return;
        }
        CALL(Mem_Free, (uint8_t *)s1.text - 1);
    }
}
