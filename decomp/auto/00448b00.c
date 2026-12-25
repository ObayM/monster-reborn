#include "../types/std.h"

/* std::string-style copy constructor (MSVC 6 basic_string): refcounted share when possible, else allocate and copy */
GAME_FN(0x448b00, THISCALL, String *, String_CopyConstruct, (String *self, String *src)) {
    uint32_t count, limit, source_length, tail;
    uint8_t *text;

    self->alloc = src->alloc;
    self->text = NULL;
    self->length = 0;
    self->room = 0;
    limit = String_NoPosition;
    source_length = src->length;
    count = source_length;
    if (limit < count)
        count = limit;

    if (self == src) {
        if (count != 0)
            CALL(String_ThrowOutOfRange);
        CALL(Str_Unshare, self);
        tail = self->length - count;
        if (tail < limit)
            limit = tail;
        if (limit != 0) {
            uint8_t *base = self->text + count;
            CALL(Mem_MoveBytes, base, base + limit, tail - limit);
            count = self->length - limit;
            if ((uint8_t)CALL(String_Reserve, self, count, 0) != 0)
                CALL(String_SetLength, self, count);
        }
        CALL(Str_Unshare, self);
        return self;
    }

    if (count != 0 && count == source_length) {
        text = src->text;
        if (text == NULL)
            text = (uint8_t *)ADDR(String_Empty);
        if (text[-1] < 0xfe) {
            self->text = NULL;
            self->length = 0;
            self->room = 0;
            text = src->text;
            if (text == NULL)
                text = (uint8_t *)ADDR(String_Empty);
            self->text = text;
            self->length = src->length;
            self->room = src->room;
            text[-1] = (uint8_t)(text[-1] + 1);
            return self;
        }
    }

    if ((uint8_t)CALL(String_Reserve, self, count, 1) != 0) {
        uint8_t *from = src->text;
        uint8_t *to;
        uint32_t i;
        if (from == NULL)
            from = (uint8_t *)ADDR(String_Empty);
        to = self->text;
        for (i = 0; i < count; i++)
            to[i] = from[i];
        CALL(String_SetLength, self, count);
    }
    return self;
}
