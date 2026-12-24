#include "../decomp.h"

/* per-frame update/draw for a screen object; takes a fast path while [this+0x410] < 0x100 */
GAME_FN(0x47f790, THISCALL, uint32_t, sub_47f790, (uint32_t this_, uint32_t arg)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t r, bl, a, owner, edi, ebx, n, obj, ecx;

    if (FIELD(int32_t, this_, 0x410) < 0x100) {
        return CALL_THIS(0x47f5c0, this_, FIELD(uint32_t, frame, 0x10));
    }
    CALL_THIS(0x47de80, this_);
    CALL_THIS(0x47e280, this_);
    CALL_CDECL(0x45d040, 1);
    bl = 0;
    r = CALL_THIS(0x5664a0, GAME_VAR(uint32_t, 0x5f33bc), 6);
    if ((r & 0xff) != 0) {
        bl = CALL_THIS(0x47f650, this_) & 0xff;
    } else {
        uint32_t o = GAME_VAR(uint32_t, 0x5f33e0);
        r = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0x38), o);
        if ((r & 0xff) != 0) {
            bl = CALL_THIS(0x47f650, this_) & 0xff;
        }
    }
    a = FIELD(uint32_t, frame, 0x10);
    CALL_CDECL(0x45d170, a, 1);
    CALL_THIS(0x47ebf0, this_, a);
    CALL_THIS(0x47ed50, this_, a);
    CALL_THIS(0x47e750, this_, a);
    CALL_THIS(0x47f240, this_, a);
    if (bl == 0) {
        owner = FIELD(uint32_t, this_, 0xc);
        r = CALL_THIS(0x5664a0, owner + 0x410, 0x14);
        if ((r & 0xff) == 0) {
            return r;
        }
    }
    CALL_CDECL(0x47dce0);
    edi = FIELD(uint32_t, this_, 0xc) + 0x38c;
    if (FIELD(uint32_t, edi, 0x18) == 0) {
        n = CALL_CDECL(0x54d760);
        ebx = edi + 0x14;
        FIELD(uint32_t, frame, 0x10) = n;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ebx, 0), 4), ebx);
        n = FIELD(uint32_t, frame, 0x10);
        if (n != 0) {
            FIELD(uint32_t, ebx, 4) = n;
            FIELD(uint32_t, ebx, 0xc) = ebx;
            FIELD(uint32_t, ebx, 8) = ebx;
        }
        ecx = FIELD(uint32_t, edi, 0x18);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ecx, 0), 0x68), ecx, 0x320, 0x258, 0);
        obj = FIELD(uint32_t, edi, 0x18);
        FIELD(uint8_t, obj, 0x7a) = 1;
    }
    ecx = FIELD(uint32_t, edi, 0x18);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ecx, 0), 0xc), ecx, a, 0, 0, 0, 0, 0);
    CALL_THIS(0x55d4f0, FIELD(uint32_t, this_, 0xc) + 0x38c, 0x13, 0x10, 0, 0x100);
    ecx = FIELD(uint32_t, this_, 4);
    return CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ecx, 0), 0), ecx, 2);
}
