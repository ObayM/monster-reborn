#include "../decomp.h"

static int32_t dwords(uint32_t first, uint32_t end)
{
    return first ? (int32_t)(end - first) >> 2 : 0;
}

/* gives self as many words as other has */
static void set_end(uint32_t *self, const uint32_t *other)
{
    if (other[1] == 0) {
        self[2] = self[1];
    } else {
        int32_t count = ((int32_t)FIELD(uint32_t, other, 8) - (int32_t)FIELD(uint32_t, other, 4)) >> 2;
        FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 4) + (uint32_t)count * 4;
    }
}

/* vector<uint32_t>::operator= (word 1 is the begin, 2 the end, 3 the end of the room) */
GAME_FN(0x45b5d0, THISCALL, uint32_t, Vector_AssignDwords, (uint32_t *self, uint32_t *other))
{
    uint32_t *other_begin, *other_end, *this_begin, *source, *destination;
    uint32_t other_count, this_count;

    if (self == other)
        return (uint32_t)self;

    other_begin = (uint32_t *)other[1];
    other_count = other_begin
        ? (uint32_t)(((int32_t)FIELD(uint32_t, other, 8) - (int32_t)(uint32_t)other_begin) >> 2)
        : 0;
    this_begin = (uint32_t *)self[1];
    this_count = this_begin
        ? (uint32_t)((int32_t)(self[2] - (uint32_t)this_begin) >> 2)
        : 0;

    if (other_count <= this_count) {
        other_end = (uint32_t *)other[2];
        source = other_begin;
        destination = this_begin;
        while (source != other_end) {
            *destination = *source;
            source++;
            destination++;
        }
        set_end(self, other);
        return (uint32_t)self;
    }

    other_count = other_begin
        ? (uint32_t)((int32_t)(other[2] - (uint32_t)other_begin) >> 2)
        : 0;
    this_count = this_begin
        ? (uint32_t)((int32_t)(self[3] - (uint32_t)this_begin) >> 2)
        : 0;

    if (other_count <= this_count) {
        uint32_t current_count = this_begin
            ? (uint32_t)((int32_t)(self[2] - (uint32_t)this_begin) >> 2)
            : 0;
        uint32_t *middle = other_begin + current_count;
        source = other_begin;
        destination = this_begin;
        while (source != middle) {
            *destination = *source;
            source++;
            destination++;
        }
        other_end = (uint32_t *)other[2];
        destination = (uint32_t *)self[2];
        source = middle;
        while (source != other_end) {
            if (destination)
                *destination = *source;
            source++;
            destination++;
        }
        set_end(self, other);
        return (uint32_t)self;
    }

    CALL(Mem_Free, this_begin);
    {
        int32_t count = dwords(other[1], other[2]);
        if (count < 0)
            count = 0;
        uint32_t *new_begin = (uint32_t *)CALL(Mem_Alloc, (uint32_t)count * 4);
        self[1] = (uint32_t)new_begin;
        other_end = (uint32_t *)other[2];
        uint32_t *cursor = new_begin;
        for (source = (uint32_t *)other[1]; source != other_end; source++) {
            if (cursor)
                *cursor = *source;
            cursor++;
        }
        self[2] = (uint32_t)cursor;
        self[3] = (uint32_t)cursor;
    }
    return (uint32_t)self;
}
