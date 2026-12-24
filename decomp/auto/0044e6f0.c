#include "../decomp.h"

/* Inserts one character at position `pos` into the copy-on-write string embedded at this+0x18,
   then invokes the notification callback 0x44e420 and bumps the counter at this+0x28. */
GAME_FN(0x44e6f0, THISCALL, void, String_InsertChar_44e6f0, (uint8_t *self, uint32_t ch, int32_t pos))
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
        CALL_CDECL(0x5c1d02);
    }

    len = FIELD(uint32_t, self, 0x20);
    if ((uint32_t)(GAME_VAR(uint32_t, 0x5da354) - len) <= 1u) {
        CALL_CDECL(0x5c1ad6);
    }

    edi = FIELD(uint32_t, self, 0x20) + 1;
    if (edi > 0xfffffffdu) {
        CALL_CDECL(0x5c1ad6);
    }

    buf = FIELD(uint8_t *, self, 0x1c);
    if (buf != NULL && buf[-1] != 0 && buf[-1] != 0xff) {
        /* shared/copy-on-write buffer: refcount byte precedes the data */
        if (edi == 0) {
            uint8_t rc = buf[-1];
            buf[-1] = (uint8_t)(rc - 1);
            CALL_THIS(0x402850, self + 0x18, edi);
            goto done;
        }
        CALL_THIS(0x402aa0, self + 0x18, edi);
    } else {
        if (edi == 0) {
            if (buf != NULL) {
                FIELD(uint32_t, self, 0x20) = 0;
                buf[0] = 0;
            }
            goto done;
        }
        if (FIELD(uint32_t, self, 0x24) < edi) {
            CALL_THIS(0x402aa0, self + 0x18, edi);
        }
    }

    {
        uint8_t *b = FIELD(uint8_t *, self, 0x1c);
        uint32_t l = FIELD(uint32_t, self, 0x20);
        uint32_t idx = (uint32_t)pos;
        CALL_CDECL(0x5c38c0, b + idx + 1, b + idx, l - idx);
    }
    {
        uint8_t *b = FIELD(uint8_t *, self, 0x1c);
        b[(uint32_t)pos] = (uint8_t)ch;
        FIELD(uint32_t, self, 0x20) = edi;
        b[edi] = 0;
    }

done:
    CALL_THIS(0x44e420, self, self + 0x18);
    FIELD(uint32_t, self, 0x28) = FIELD(uint32_t, self, 0x28) + 1;
}
