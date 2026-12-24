#include "../decomp.h"

/* std::string (VC6) _Copy(size): moves the text into a bigger buffer and drops the old one.
   The byte in front of the text counts how many other strings share it. */
typedef struct {
    uint8_t alloc;
    uint8_t unused[3];
    uint8_t *text;
    uint32_t length;
    uint32_t capacity;
} StdString;
_Static_assert(offsetof(StdString, text) == 4 && offsetof(StdString, capacity) == 0xc, "StdString");

GAME_FN(0x402aa0, THISCALL, void, String_Copy_402aa0, (StdString *self, uint32_t size)) {
    uint32_t capacity = size | 0x1f;
    if (capacity > 0xfffffffd)
        capacity = size;
    int32_t bytes = (int32_t)(capacity + 2);
    uint8_t *buffer = (uint8_t *)CALL_CDECL(0x54a1d0, bytes < 0 ? 0 : bytes);

    uint32_t length = self->length;
    if (length > capacity)
        length = capacity;
    for (uint32_t i = 0; i < length; i++)
        buffer[1 + i] = self->text[i];

    length = self->length;
    if (self->text) {
        uint8_t shared = self->text[-1];
        if (shared == 0 || shared == 0xff)
            CALL_CDECL(0x54a2d0, self->text - 1);
        else
            self->text[-1] = shared - 1;
    }

    self->text = buffer + 1;
    self->length = 0;
    buffer[0] = 0;
    self->capacity = capacity;
    if (length > capacity)
        length = capacity;
    self->length = length;
    self->text[length] = 0;
}
