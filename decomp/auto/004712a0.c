#include "../types/std.h"

/* Gets the file-name part after the last slash/backslash up to the last dot, replaces the string with it, and returns its start index. */
GAME_FN(0x4712a0, STDCALL, uint32_t, ListScreen_CutToBaseName, (String *self)) {
    String part;
    uint32_t length;
    uint32_t dot, slash, index;
    uint32_t part_ptr, part_length, no_position, count;
    uint32_t end, part_count, start, saved_start;

    length = self->length;
    if ((int32_t)length <= 0) {
        return 0;
    }

    dot = 0;
    slash = 0;
    index = 0;

    for (;;) {
        uint8_t c;
        uint32_t text;
        /* std::string's operator[]: the text is made unshared before it is looked at */
        if (length < index || (text = FIELD(uint32_t, self, 4)) == 0) {
            c = *(uint8_t *)ADDR(String_Empty);
        } else {
            uint8_t users = *(uint8_t *)(text - 1);
            if (users != 0 && users != 0xff)
                CALL(String_Reserve, self, length, 0);
            text = FIELD(uint32_t, self, 4);
            if (text != 0)
                *(uint8_t *)(text - 1) = 0xff;
            c = *(uint8_t *)(text + index);
        }

        if (c == '.')
            dot = index;
        else if (c == '/' || c == '\\')
            slash = index;

        length = self->length;
        index++;
        if ((int32_t)length <= (int32_t)index)
            break;
    }

    if (slash == 0) {
        return 0;
    }

    if ((int32_t)slash < (int32_t)dot) {
        end = dot;
    } else {
        end = length;
    }
    part_count = end - slash - 1;
    start = slash + 1;
    saved_start = start;

    part_ptr = CALL(String_Substr, self, &part, start, part_count);
    String *other = (String *)part_ptr;
    part_length = other->length;
    no_position = String_NoPosition;
    count = part_length;
    if (no_position < count) {
        count = no_position;
    }

    if ((uint32_t)self == part_ptr) {
        CALL(String_Erase, self, count, no_position);
        CALL(String_Erase, self, 0, 0);
    } else {
        int shallow = 0;
        if (count != 0 && count == part_length) {
            uint32_t source_text = (uint32_t)other->text;
            if (source_text == 0) {
                source_text = ADDR(String_Empty);
            }
            if (FIELD(uint8_t, source_text, -1) < 0xfe) {
                uint32_t shared_text;
                CALL(String_Tidy, self, 1);
                shared_text = (uint32_t)other->text;
                if (shared_text == 0) {
                    shared_text = ADDR(String_Empty);
                }
                FIELD(uint32_t, self, 4) = shared_text;
                self->length = other->length;
                self->room = other->room;
                FIELD(uint8_t, shared_text, -1) = (uint8_t)(FIELD(uint8_t, shared_text, -1) + 1);
                shallow = 1;
            }
        }
        if (!shallow) {
            uint32_t reserved;
            reserved = CALL(String_Reserve, self, count, 1);
            if ((reserved & 0xff) != 0) {
                uint32_t source_text, dest_text, copy_count, words, k;
                source_text = (uint32_t)other->text;
                if (source_text == 0) {
                    source_text = ADDR(String_Empty);
                }
                dest_text = FIELD(uint32_t, self, 4);
                copy_count = count;
                words = copy_count >> 2;
                for (k = 0; k < words; k++) {
                    FIELD(uint32_t, dest_text, k * 4) = FIELD(uint32_t, source_text, k * 4);
                }
                for (k = words * 4; k < copy_count; k++) {
                    FIELD(uint8_t, dest_text, k) = FIELD(uint8_t, source_text, k);
                }
                {
                    uint32_t dest;
                    dest = FIELD(uint32_t, self, 4);
                    self->length = count;
                    FIELD(uint8_t, dest, count) = 0;
                }
            }
        }
    }

    if (part.text != 0) {
        uint8_t *users = (uint8_t *)part.text - 1;
        uint8_t count = *users;
        if (count != 0 && count != 0xff)
            *users = (uint8_t)(count - 1);
        else
            CALL(Mem_Free, users);
    }

    return saved_start;
}
