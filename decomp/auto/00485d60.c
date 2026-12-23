#include "../decomp.h"

/* releases the owned buffers, sub-objects and refcounted strings of an object, then installs its base vtable */
static void ReleaseRefStr_485d60(uint32_t p)
{
    if (p != 0) {
        uint8_t *hdr = (uint8_t *)(p - 1);
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
}

GAME_FN(0x485d60, THISCALL, void, Obj_Shutdown_485d60, (uint8_t *self)) {
    uint32_t p = *(uint32_t *)(self + 0xbfc);
    uint32_t end = *(uint32_t *)(self + 0xc00);
    while (p != end) {
        uint32_t vtbl = *(uint32_t *)p;
        CALL_THIS(*(uint32_t *)vtbl, p, 0);
        p += 0x10;
    }
    CALL_CDECL(0x54a2d0, *(uint32_t *)(self + 0xbfc));
    *(uint32_t *)(self + 0xbfc) = 0;
    *(uint32_t *)(self + 0xc00) = 0;
    *(uint32_t *)(self + 0xc04) = 0;

    CALL_THIS(0x547880, self + 0x9d8);
    CALL_THIS(0x4a6680, self + 0x7c4);
    CALL_THIS(0x566300, self + 0x1f8);
    *(uint32_t *)(self + 0x11c) = 0x5da90c;
    CALL_THIS(0x544a40, self + 0x19c);
    CALL_THIS(0x4a9db0, self + 0x11c);
    CALL_THIS(0x45b9f0, self + 0x10c);
    CALL_THIS(0x402850, self + 0xf4, 1);

    ReleaseRefStr_485d60(*(uint32_t *)(self + 0xc0));
    *(uint32_t *)(self + 0xc0) = 0;
    *(uint32_t *)(self + 0xc4) = 0;
    *(uint32_t *)(self + 0xc8) = 0;

    ReleaseRefStr_485d60(*(uint32_t *)(self + 0xac));
    *(uint32_t *)(self + 0xac) = 0;
    *(uint32_t *)(self + 0xb0) = 0;
    *(uint32_t *)(self + 0xb4) = 0;

    CALL_THIS(0x402850, self + 0x8c, 1);
    *(uint32_t *)(self + 0x10) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x10, 0x7fffffff);
    CALL_THIS(0x41cdc0, self + 0x6c);
    CALL_THIS(0x41cd70, self + 0x6c);
    CALL_THIS(0x549630, self + 0x10);
    *(uint32_t *)self = 0x5db258;
}
