#include "../decomp.h"

/* constructor: initializes sub-objects with vtables, allocates a 4-byte object, attaches it to the embedded list at 0x4c */
GAME_FN(0x549520, THISCALL, uint32_t, sub_549520, (uint32_t this_)) {
    uint32_t esi = this_;
    uint32_t edi;
    uint32_t p;
    uint32_t obj;

    FIELD(uint32_t, esi, 0x0c) = 0x5dc0e8;
    FIELD(uint32_t, esi, 0x10) = 0;
    FIELD(uint8_t, esi, 0x14) = 0;
    FIELD(uint32_t, esi, 0x18) = 0x5dbd20;
    FIELD(uint32_t, esi, 0x1c) = 0;
    FIELD(uint8_t, esi, 0x20) = 0;
    FIELD(uint32_t, esi, 0x24) = 0x5dbd20;
    FIELD(uint32_t, esi, 0x28) = 0;
    FIELD(uint8_t, esi, 0x2c) = 0;
    FIELD(uint32_t, esi, 0x30) = 0x5dca4c;
    FIELD(uint32_t, esi, 0x34) = 0;
    FIELD(uint8_t, esi, 0x38) = 0;
    FIELD(uint32_t, esi, 0x3c) = 0x5dca48;
    FIELD(uint32_t, esi, 0x40) = 0;
    FIELD(uint8_t, esi, 0x44) = 0;
    edi = esi + 0x4c;
    FIELD(uint32_t, edi, 0x4) = 0;
    FIELD(uint32_t, edi, 0x0) = 0x5da558;
    FIELD(uint32_t, edi, 0xc) = 0;
    FIELD(uint32_t, edi, 0x8) = 0;
    FIELD(uint32_t, esi, 0x00) = 0x5dc9fc;
    FIELD(uint32_t, esi, 0x04) = 0;
    FIELD(uint8_t, esi, 0x48) = 1;

    p = CALL_CDECL(0x54a1d0, 4);
    if (p != 0) {
        FIELD(uint32_t, p, 0) = 0x5dc9f4;
        obj = p;
    } else {
        obj = 0;
    }
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, edi, 0), 4), edi);
    if (obj != 0) {
        FIELD(uint32_t, edi, 0x4) = obj;
        FIELD(uint32_t, edi, 0xc) = edi;
        FIELD(uint32_t, edi, 0x8) = edi;
    }
    return esi;
}
