#include "../decomp.h"

/* Inserts one character at position `pos` into the copy-on-write string embedded at this+0x18,
   then invokes the notification callback TextInput_SetText and bumps the counter at this+0x28. */
GAME_FN(0x44e6f0, THISCALL, void, TextInput_InsertChar, (uint8_t *self, uint32_t ch, int32_t pos))
{
    uint32_t len;
    uint32_t edi;
    uint8_t *buf;

    if (pos < 0) {
        pos = (int32_t)FIELD(uint32_t, self, 0x20);
    }
    if (pos > (int32_t)FIELD(uint32_t, self, 0x20)) {
        return;
    }

    if (FIELD(uint32_t, self, 0x20) < (uint32_t)pos) {
        CALL(String_ThrowOutOfRange);
    }

    len = FIELD(uint32_t, self, 0x20);
    if ((uint32_t)(String_NoPosition - len) <= 1u) {
        CALL(String_ThrowLengthError);
    }

    edi = FIELD(uint32_t, self, 0x20) + 1;
    if (edi > 0xfffffffdu) {
        CALL(String_ThrowLengthError);
    }

    buf = FIELD(uint8_t *, self, 0x1c);
    if (buf != NULL && buf[-1] != 0 && buf[-1] != 0xff) {
        /* shared/copy-on-write buffer: refcount byte precedes the data */
        if (edi == 0) {
            uint8_t rc = buf[-1];
            buf[-1] = (uint8_t)(rc - 1);
            CALL(String_Tidy, self + 0x18, edi);
            goto done;
        }
        CALL(String_Grow, self + 0x18, edi);
    } else {
        if (edi == 0) {
            if (buf != NULL) {
                FIELD(uint32_t, self, 0x20) = 0;
                buf[0] = 0;
            }
            goto done;
        }
        if (FIELD(uint32_t, self, 0x24) < edi) {
            CALL(String_Grow, self + 0x18, edi);
        }
    }

    {
        uint8_t *b = FIELD(uint8_t *, self, 0x1c);
        uint32_t l = FIELD(uint32_t, self, 0x20);
        uint32_t idx = (uint32_t)pos;
        CALL(Mem_MoveBytes, b + idx + 1, b + idx, l - idx);
    }
    {
        uint8_t *b = FIELD(uint8_t *, self, 0x1c);
        b[(uint32_t)pos] = (uint8_t)ch;
        FIELD(uint32_t, self, 0x20) = edi;
        b[edi] = 0;
    }

done:
    CALL(TextInput_SetText, self, self + 0x18);
    FIELD(uint32_t, self, 0x28) = FIELD(uint32_t, self, 0x28) + 1;
}
