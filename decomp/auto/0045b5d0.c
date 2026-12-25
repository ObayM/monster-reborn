#include "../decomp.h"

/* vector<uint32_t>::operator= (begin at 0x4, end at 0x8, capacity end at 0xc) */
GAME_FN(0x45b5d0, THISCALL, uint32_t, Vector_AssignDwords, (uint32_t *self, uint32_t *other)) {
    uint32_t *other_begin, *other_end, *this_begin, *source, *destination, *middle;
    uint32_t other_count, this_count;

    if (self == other) return (uint32_t)self;

    other_begin = (uint32_t *)FIELD(uint32_t, other, 4);
    other_count = other_begin
        ? (uint32_t)(((int32_t)FIELD(uint32_t, other, 8) - (int32_t)(uint32_t)other_begin) >> 2)
        : 0;
    this_begin = (uint32_t *)FIELD(uint32_t, self, 4);
    this_count = this_begin
        ? (uint32_t)(((int32_t)FIELD(uint32_t, self, 8) - (int32_t)(uint32_t)this_begin) >> 2)
        : 0;

    if (other_count <= this_count) {
        other_end = (uint32_t *)FIELD(uint32_t, other, 8);
        source = other_begin;
        destination = this_begin;
        while (source != other_end) {
            *destination = *source;
            source++;
            destination++;
        }
        if (FIELD(uint32_t, other, 4) == 0) {
            FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 4);
        } else {
            int32_t count = ((int32_t)FIELD(uint32_t, other, 8) - (int32_t)FIELD(uint32_t, other, 4)) >> 2;
            FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 4) + (uint32_t)count * 4;
        }
        return (uint32_t)self;
    }

    other_count = other_begin
        ? (uint32_t)(((int32_t)FIELD(uint32_t, other, 8) - (int32_t)(uint32_t)other_begin) >> 2)
        : 0;
    this_count = this_begin
        ? (uint32_t)(((int32_t)FIELD(uint32_t, self, 0xc) - (int32_t)(uint32_t)this_begin) >> 2)
        : 0;

    if (other_count <= this_count) {
        uint32_t current_count = this_begin
            ? (uint32_t)(((int32_t)FIELD(uint32_t, self, 8) - (int32_t)(uint32_t)this_begin) >> 2)
            : 0;
        middle = other_begin + current_count;
        source = other_begin;
        destination = this_begin;
        while (source != middle) {
            *destination = *source;
            source++;
            destination++;
        }
        other_end = (uint32_t *)FIELD(uint32_t, other, 8);
        destination = (uint32_t *)FIELD(uint32_t, self, 8);
        source = middle;
        while (source != other_end) {
            if (destination) *destination = *source;
            source++;
            destination++;
        }
        if (FIELD(uint32_t, other, 4) == 0) {
            FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 4);
        } else {
            int32_t count = ((int32_t)FIELD(uint32_t, other, 8) - (int32_t)FIELD(uint32_t, other, 4)) >> 2;
            FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 4) + (uint32_t)count * 4;
        }
        return (uint32_t)self;
    }

    CALL(Mem_Free, this_begin);
    {
        int32_t count;
        uint32_t *new_begin, *cursor;

        if (FIELD(uint32_t, other, 4) == 0) {
            count = 0;
        } else {
            count = ((int32_t)FIELD(uint32_t, other, 8) - (int32_t)FIELD(uint32_t, other, 4)) >> 2;
        }
        if (count < 0) count = 0;

        new_begin = (uint32_t *)CALL(Mem_Alloc, (uint32_t)count * 4);
        FIELD(uint32_t, self, 4) = (uint32_t)new_begin;
        other_end = (uint32_t *)FIELD(uint32_t, other, 8);
        cursor = new_begin;
        for (source = (uint32_t *)FIELD(uint32_t, other, 4); source != other_end; source++) {
            if (cursor) *cursor = *source;
            cursor++;
        }
        FIELD(uint32_t, self, 8) = (uint32_t)cursor;
        FIELD(uint32_t, self, 0xc) = (uint32_t)cursor;
    }
    return (uint32_t)self;
}
