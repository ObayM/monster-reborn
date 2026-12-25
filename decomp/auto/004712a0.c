#include "../decomp.h"

/* Gets the file-name part after the last slash/backslash up to the last dot, replaces the string with it, and returns its start index. */
GAME_FN(0x4712a0, STDCALL, uint32_t, ListScreen_CutToBaseName, (uint32_t self)) {
    uint8_t part_storage[16];
    uint32_t length;
    uint32_t dot, slash, index;
    uint32_t part_ptr, part_length, no_position, count;
    uint32_t end, part_count, start, saved_start;

    length = *(uint32_t *)(uintptr_t)(self + 8);
    if ((int32_t)length <= 0) {
        return 0;
    }

    dot = 0;
    slash = 0;
    index = 0;

    for (;;) {
        uint8_t c;
        uint32_t text;

        if (length < index || (text = *(uint32_t *)(uintptr_t)(self + 4)) == 0) {
            c = *(uint8_t *)(uintptr_t)ADDR(String_Empty);
        } else {
            uint8_t users;
            users = *(uint8_t *)(uintptr_t)(text - 1);
            if (users != 0 && users != 0xff) {
                CALL(String_Reserve, self, length, 0);
            }
            text = *(uint32_t *)(uintptr_t)(self + 4);
            if (text != 0) {
                *(uint8_t *)(uintptr_t)(text - 1) = 0xff;
            }
            c = *(uint8_t *)(uintptr_t)(text + index);
        }

        if (c == '.') {
            dot = index;
        } else if (c == '/' || c == '\\') {
            slash = index;
        }

        length = *(uint32_t *)(uintptr_t)(self + 8);
        index = index + 1;
        if ((int32_t)length <= (int32_t)index) {
            break;
        }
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

    part_ptr = CALL(String_Substr, self, (uint32_t)(uintptr_t)part_storage, start, part_count);
    part_length = *(uint32_t *)(uintptr_t)(part_ptr + 8);
    no_position = String_NoPosition;
    count = part_length;
    if (no_position < count) {
        count = no_position;
    }

    if (self == part_ptr) {
        CALL(String_Erase, self, count, no_position);
        CALL(String_Erase, self, 0, 0);
    } else {
        int shallow = 0;
        if (count != 0 && count == part_length) {
            uint32_t source_text = *(uint32_t *)(uintptr_t)(part_ptr + 4);
            if (source_text == 0) {
                source_text = ADDR(String_Empty);
            }
            if (*(uint8_t *)(uintptr_t)(source_text - 1) < 0xfe) {
                uint32_t shared_text;
                uint32_t shared_length;
                uint32_t shared_room;
                CALL(String_Tidy, self, 1);
                shared_text = *(uint32_t *)(uintptr_t)(part_ptr + 4);
                if (shared_text == 0) {
                    shared_text = ADDR(String_Empty);
                }
                *(uint32_t *)(uintptr_t)(self + 4) = shared_text;
                shared_length = *(uint32_t *)(uintptr_t)(part_ptr + 8);
                *(uint32_t *)(uintptr_t)(self + 8) = shared_length;
                shared_room = *(uint32_t *)(uintptr_t)(part_ptr + 0xc);
                *(uint32_t *)(uintptr_t)(self + 0xc) = shared_room;
                *(uint8_t *)(uintptr_t)(shared_text - 1) =
                    (uint8_t)(*(uint8_t *)(uintptr_t)(shared_text - 1) + 1);
                shallow = 1;
            }
        }
        if (!shallow) {
            uint32_t reserved;
            reserved = CALL(String_Reserve, self, count, 1);
            if ((reserved & 0xff) != 0) {
                uint32_t source_text, dest_text, copy_count, words, k;
                source_text = *(uint32_t *)(uintptr_t)(part_ptr + 4);
                if (source_text == 0) {
                    source_text = ADDR(String_Empty);
                }
                dest_text = *(uint32_t *)(uintptr_t)(self + 4);
                copy_count = count;
                words = copy_count >> 2;
                for (k = 0; k < words; k++) {
                    *(uint32_t *)(uintptr_t)(dest_text + k * 4) =
                        *(uint32_t *)(uintptr_t)(source_text + k * 4);
                }
                for (k = words * 4; k < copy_count; k++) {
                    *(uint8_t *)(uintptr_t)(dest_text + k) = *(uint8_t *)(uintptr_t)(source_text + k);
                }
                {
                    uint32_t dest;
                    dest = *(uint32_t *)(uintptr_t)(self + 4);
                    *(uint32_t *)(uintptr_t)(self + 8) = count;
                    *(uint8_t *)(uintptr_t)(dest + count) = 0;
                }
            }
        }
    }

    {
        uint32_t local_text;
        local_text = *(uint32_t *)(uintptr_t)((uint32_t)(uintptr_t)part_storage + 4);
        if (local_text != 0) {
            uint8_t *users_ptr = (uint8_t *)(uintptr_t)(local_text - 1);
            uint8_t users = *users_ptr;
            if (users != 0 && users != 0xff) {
                *users_ptr = (uint8_t)(users - 1);
            } else {
                CALL(Mem_Free, (uint32_t)(uintptr_t)users_ptr);
            }
        }
    }

    return saved_start;
}
