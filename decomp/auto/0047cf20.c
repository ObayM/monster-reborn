#include "../decomp.h"

/* Destroys a large composite object, tearing down its members and owned buffers before invoking the base destructor. */
GAME_FN(0x47cf20, THISCALL, uint32_t, Obj_Dtor_47cf20, (uint8_t *self))
{
    uint32_t p;

    CALL_THIS(0x402850, self + 0x34c, 1);

    FIELD(uint32_t, self, 0x2d0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x2d0, 0x7fffffff);

    CALL_THIS(0x41cdc0, self + 0x32c);
    CALL_THIS(0x41cd70, self + 0x32c);
    CALL_THIS(0x549630, self + 0x2d0);

    FIELD(uint32_t, self, 0x26c) = 0x5daa98;
    FIELD(uint32_t, self, 0x270) = 0x5daa58;
    CALL_THIS(0x448db0, self + 0x270);
    FIELD(uint32_t, self, 0x270) = 0x5da448;

    p = FIELD(uint32_t, self, 0x260);
    if (p != 0) {
        uint8_t b = *(uint8_t *)(p - 1);
        if (b == 0 || b == 0xff) {
            CALL_CDECL(0x54a2d0, (void *)(p - 1));
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(b - 1);
        }
    }
    FIELD(uint32_t, self, 0x260) = 0;
    FIELD(uint32_t, self, 0x264) = 0;
    FIELD(uint32_t, self, 0x268) = 0;

    FIELD(uint32_t, self, 0x1e0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x1e0, 0x7fffffff);

    CALL_THIS(0x41cdc0, self + 0x23c);
    CALL_THIS(0x41cd70, self + 0x23c);
    CALL_THIS(0x549630, self + 0x1e0);

    FIELD(uint32_t, self, 0x0) = 0x5da88c;

    FIELD(uint32_t, self, 0xdc) = 0x5da90c;
    CALL_THIS(0x544a40, self + 0x15c);
    CALL_THIS(0x4a9db0, self + 0xdc);

    CALL_THIS(0x41cc90, self + 0xcc);
    FIELD(uint32_t, self, 0xc8) = 0x5da8dc;

    FIELD(uint32_t, self, 0xb8) = 0x5da904;
    CALL_THIS(0x443050, self + 0xb8);
    FIELD(uint32_t, self, 0xb8) = 0x5da448;

    CALL_THIS(0x402850, self + 0xa8, 1);
    CALL_THIS(0x402850, self + 0x98, 1);
    CALL_THIS(0x40eb30, self + 0x1c);
    CALL_THIS(0x4187f0, self + 0x18);

    return CALL_THIS(0x45cfe0, self);
}
