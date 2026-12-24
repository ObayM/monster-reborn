#include "../decomp.h"

/* copies a substring of a by-value string argument into a temporary string, forwards it, then releases the argument's refcounted buffer */
GAME_FN(0x44b100, THISCALL, uint32_t, sub_44b100,
        (uint32_t self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5))
{
    union {
        uint32_t d[4];
        uint8_t b[16];
    } local;
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t edi;

    local.b[0] = frame[0x34];
    local.b[1] = ORIG_STACK(uint8_t, 1);
    local.b[2] = ORIG_STACK(uint8_t, 2);
    local.b[3] = ORIG_STACK(uint8_t, 3);
    local.d[1] = 0;
    local.d[2] = 0;
    local.d[3] = 0;

    CALL_THIS(0x403f40, (uint32_t)&local, (uint32_t)(frame + 0x34), 0,
              GAME_VAR(uint32_t, 0x5da354));

    edi = CALL_THIS(0x55da10, self + 0x14, local.d[0], local.d[1], local.d[2], local.d[3]);

    if (edi == 0) {
        *(uint8_t *)(self + 0x28) = 0;
        *(uint32_t *)(self + 0x2c) = 0;
        edi = CALL_THIS(0x44ad50, self, *(uint32_t *)(frame + 0x44));
        if (edi == 0) {
            uint32_t v = *(uint32_t *)(self + 0x8);
            *(uint8_t *)(self + 0x8c) = 1;
            *(uint32_t *)(self + 0x30) = v;
        }
    }

    CALL_THIS(0x55d890, self + 0x14);

    {
        uint32_t refptr = *(uint32_t *)(frame + 0x38);
        if (refptr != 0) {
            uint8_t c = *(uint8_t *)(refptr - 1);
            if (c == 0 || c == 0xff) {
                CALL_CDECL(0x54a2d0, refptr - 1);
            } else {
                *(uint8_t *)(refptr - 1) = (uint8_t)(c - 1);
            }
        }
    }

    return edi;
}
