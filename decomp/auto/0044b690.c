#include "../decomp.h"

/* vector<char>-style container: insert one byte at position pos, returning pointer to it */
typedef struct CharVec {
    uint32_t field0;   /* 0x00 */
    uint8_t *begin;    /* 0x04 */
    uint8_t *end;      /* 0x08 */
    uint8_t *cap;      /* 0x0c */
} CharVec;
_Static_assert(offsetof(CharVec, field0) == 0 && offsetof(CharVec, begin) == 4 &&
               offsetof(CharVec, end) == 8 && offsetof(CharVec, cap) == 0xc, "CharVec");

GAME_FN(0x44b690, THISCALL, uint8_t *, Vector_InsertByte, (CharVec *self, uint8_t *pos, uint8_t *value)) {
    uint32_t initial_end = (uint32_t)self->end;
    uint32_t capacity = (uint32_t)self->cap;
    uint32_t initial_begin = (uint32_t)self->begin;
    uint32_t spare = capacity - initial_end;
    uint32_t offset = (uint32_t)pos - initial_begin;

    if (spare >= 1) {
        uint32_t current_end = initial_end;
        if (current_end - (uint32_t)pos >= 1) {
            uint32_t last = current_end - 1;
            CALL_THIS(AT_Vector_CopyBytes, self, (uint8_t *)last, (uint8_t *)current_end, (uint8_t *)current_end);
            current_end = (uint32_t)self->end;
            uint32_t source = current_end - 1;
            uint32_t destination = current_end;
            if ((uint32_t)pos != source) {
                do {
                    uint8_t byte = *(uint8_t *)(source - 1);
                    source--;
                    destination--;
                    *(uint8_t *)destination = byte;
                } while ((uint32_t)pos != source);
            }
            uint32_t fill_end = (uint32_t)pos + 1;
            uint32_t cursor = (uint32_t)pos;
            if (cursor != fill_end) {
                do {
                    *(uint8_t *)cursor = *value;
                    cursor++;
                } while (cursor != fill_end);
            }
        } else {
            CALL_THIS(AT_Vector_CopyBytes, self, pos, (uint8_t *)current_end,
                      (uint8_t *)((uint32_t)pos + 1));
            current_end = (uint32_t)self->end;
            uint32_t count = (uint32_t)pos - current_end + 1;
            CALL_THIS(AT_Vector_FillBytes, self, (uint8_t *)current_end, count, value);
            current_end = (uint32_t)self->end;
            uint32_t cursor = (uint32_t)pos;
            while (cursor != current_end) {
                *(uint8_t *)cursor = *value;
                cursor++;
            }
        }
        self->end = (uint8_t *)((uint32_t)self->end + 1);
        return (uint8_t *)((uint32_t)self->begin + offset);
    }

    {
        uint32_t size = initial_end - initial_begin;
        uint32_t extra = (initial_begin != 0) ? ((size > 1) ? size : 1) : 1;
        uint32_t base = (initial_begin != 0) ? size : 0;
        uint32_t new_capacity = base + extra;
        uint32_t alloc_size = ((int32_t)new_capacity >= 0) ? new_capacity : 0;
        uint8_t *new_buffer = (uint8_t *)CALL(Mem_Alloc, alloc_size);

        uint32_t source = (uint32_t)self->begin;
        uint32_t destination = (uint32_t)new_buffer;
        if (source != (uint32_t)pos) {
            do {
                CALL(Vector_ConstructByte, destination, source);
                destination++;
                source++;
            } while (source != (uint32_t)pos);
        }
        CALL(Vector_ConstructByte, destination, (uint32_t)value);

        uint32_t destination_after = destination + 1;
        uint32_t old_end = (uint32_t)self->end;
        uint32_t tail_source = (uint32_t)pos;
        if (tail_source != old_end) {
            do {
                CALL(Vector_ConstructByte, destination_after, tail_source);
                tail_source++;
                destination_after++;
            } while (tail_source != old_end);
        }

        uint32_t old_begin = (uint32_t)self->begin;
        CALL(Mem_Free, old_begin);

        self->cap = (uint8_t *)((uint32_t)new_buffer + new_capacity);
        uint32_t previous_begin = (uint32_t)self->begin;
        if (previous_begin == 0) {
            self->begin = new_buffer;
            self->end = (uint8_t *)((uint32_t)new_buffer + 1);
            return (uint8_t *)((uint32_t)new_buffer + offset);
        } else {
            uint32_t old_size = (uint32_t)self->end - previous_begin;
            self->begin = new_buffer;
            self->end = (uint8_t *)((uint32_t)new_buffer + old_size + 1);
            return (uint8_t *)((uint32_t)new_buffer + offset);
        }
    }
}
