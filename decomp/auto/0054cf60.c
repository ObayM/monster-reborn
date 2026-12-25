#include "../decomp.h"

/* shared wide string buffer: releases or detaches the old text, or makes room for size characters */
typedef struct WideStr54d270 {
    uint32_t reserved; /* 0x00 */
    uint32_t text;     /* 0x04  wide text, users byte at text-1 */
    uint32_t length;   /* 0x08 */
    uint32_t capacity; /* 0x0c */
} WideStr54d270;

/* the wide cousin of Text_Release and String_Free: counts the users byte in front of the text
 * down, or frees the block, which starts one wide char before the text; empties the string and
 * returns the address the caller passes on */
static uint32_t WideText_Free(WideStr54d270 *self)
{
    uint32_t text = self->text;
    uint32_t report = text;
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff)
            report = CALL(Mem_Free, text - 2);
        else
            *(uint8_t *)(text - 1) = users - 1;
    }
    self->text = 0;
    self->length = 0;
    self->capacity = 0;
    return report & 0xffffff00;
}

GAME_FN(0x54cf60, THISCALL, uint32_t, WideString_Reserve,
        (WideStr54d270 *self, uint32_t size, uint32_t flag))
{
    uint8_t discard = (uint8_t)flag;

    if (size > 0x7ffffffd)
        CALL(String_ThrowLengthError);

    uint32_t data = self->text;

    /* the text is still shared with other strings: size 0 only lets go of it,
     * otherwise Grow takes it over */
    if (data != 0) {
        uint8_t users = *(uint8_t *)(data - 1);
        if (users != 0 && users != 0xff) {
            if (size == 0)
                return WideText_Free(self);
            return (CALL(WideString_Grow, self, size) & 0xffffff00) | 1;
        }
    }

    if (size == 0) {
        if (discard == 0) {
            if (data != 0) {
                self->length = 0;
                *(uint16_t *)data = 0;
            }
            return data & 0xffffff00;
        }
        return WideText_Free(self);
    }

    if (discard != 0) {
        uint32_t capacity = self->capacity;
        if (capacity <= 0x1f && capacity >= size)
            return (data & 0xffffff00) | 1;
        WideText_Free(self);
        return (CALL(WideString_Grow, self, size) & 0xffffff00) | 1;
    }

    if (self->capacity >= size)
        return (data & 0xffffff00) | 1;
    return (CALL(WideString_Grow, self, size) & 0xffffff00) | 1;
}
