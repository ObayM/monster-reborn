#include "../types/std.h"

/* std::string::assign(count, ch): fill with count copies of ch, reusing or replacing storage */
GAME_FN(0x560d60, THISCALL, String *, String_AssignFill, (String *self, uint32_t count, int32_t chArg)) {
    uint8_t fillByte = (uint8_t)chArg;
    int needAlloc = 1;

    if (count == 0xffffffff) {
        CALL(String_ThrowLengthError);
        CALL(String_ThrowLengthError);
    } else if (count > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }

    uint8_t *text = self->text;
    if (text == NULL || text[-1] == 0 || text[-1] == 0xff) {
        if (count == 0) {
            CALL(String_Tidy, self, 1);
            return self;
        }
        uint32_t room = self->room;
        if (room <= 0x1f && count <= room) {
            needAlloc = 0;
        } else {
            CALL(String_Tidy, self, 1);
        }
    } else {
        if (count == 0) {
            text[-1] = (uint8_t)(text[-1] - 1);
            String_Reset(self);
            return self;
        }
    }
    if (needAlloc) {
        CALL(String_Grow, self, count);
    }

    text = self->text;
    uint32_t word = (uint32_t)fillByte | ((uint32_t)fillByte << 8);
    word = word | (word << 16);

    uint32_t dst = (uint32_t)(uintptr_t)text;
    for (uint32_t i = count >> 2; i != 0; i--) {
        *(volatile uint32_t *)(uintptr_t)dst = word;
        dst += 4;
    }
    for (uint32_t i = count & 3; i != 0; i--) {
        *(volatile uint8_t *)(uintptr_t)dst = fillByte;
        dst += 1;
    }

    uint32_t bufAddr = (uint32_t)(uintptr_t)self->text;
    self->length = count;
    *(volatile uint8_t *)(uintptr_t)(bufAddr + count) = 0;
    return self;
}
