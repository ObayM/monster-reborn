#include "../decomp.h"

/* copies a pair of vector objects (and trailing POD data) from one block of the struct to another,
   resizing/copying in place or reallocating as needed */
GAME_FN(0x47be60, THISCALL, uint32_t, JapaneseText_KeepCurrentStyle, (uint8_t *self)) {
    uint8_t *edi = self;
    uint8_t *ebx = edi - 0x320;
    uint8_t *esi = edi - 0x390;
    uint32_t size_ebx, size_esi;

    FIELD(uint32_t, edi, -0x3b4) = FIELD(uint32_t, edi, -0x344);
    FIELD(uint32_t, edi, -0x3b0) = FIELD(uint32_t, edi, -0x340);
    FIELD(uint32_t, edi, -0x3ac) = FIELD(uint32_t, edi, -0x33c);
    FIELD(uint32_t, edi, -0x3a8) = FIELD(uint32_t, edi, -0x338);
    FIELD(uint32_t, edi, -0x3a4) = FIELD(uint32_t, edi, -0x334);
    FIELD(uint32_t, edi, -0x3a0) = FIELD(uint32_t, edi, -0x330);
    FIELD(uint32_t, edi, -0x39c) = FIELD(uint32_t, edi, -0x32c);
    FIELD(uint32_t, edi, -0x398) = FIELD(uint32_t, edi, -0x328);
    FIELD(uint32_t, edi, -0x394) = FIELD(uint32_t, edi, -0x324);

    if (esi != ebx) {
        uint32_t b4 = FIELD(uint32_t, ebx, 4);
        if (b4 == 0) size_ebx = 0;
        else size_ebx = (uint32_t)((int32_t)(FIELD(uint32_t, ebx, 8) - b4) >> 2);
        uint32_t s4 = FIELD(uint32_t, esi, 4);
        if (s4 == 0) size_esi = 0;
        else size_esi = (uint32_t)((int32_t)(FIELD(uint32_t, esi, 8) - s4) >> 2);

        if (!(size_ebx > size_esi)) {
            uint32_t r = CALL(Vector_CopyDwords, FIELD(uint32_t, ebx, 4), FIELD(uint32_t, ebx, 8), FIELD(uint32_t, esi, 4));
            CALL(Vector8_DestroyNothing, r, FIELD(uint32_t, esi, 8));
            size_ebx = CALL(Vector_Size, ebx);
            FIELD(uint32_t, esi, 8) = FIELD(uint32_t, esi, 4) + size_ebx * 4;
        } else {
            size_ebx = CALL(Vector_Size, ebx);
            uint32_t cap = CALL(Vector_Capacity, esi);
            if (size_ebx > cap) {
                CALL(Vector8_DestroyNothing, FIELD(uint32_t, esi, 4), FIELD(uint32_t, esi, 8));
                CALL(Mem_Free, FIELD(uint32_t, esi, 4));
                uint32_t n = CALL(Vector_Size, ebx);
                if ((int32_t)n < 0) n = 0;
                uint32_t buf = CALL(Mem_Alloc, n * 4);
                FIELD(uint32_t, esi, 4) = buf;
                uint32_t end = CALL(Vector_CopyDwordsTo, FIELD(uint32_t, ebx, 4), FIELD(uint32_t, ebx, 8), buf);
                FIELD(uint32_t, esi, 8) = end;
                FIELD(uint32_t, esi, 0xc) = end;
            } else {
                uint32_t bbegin = FIELD(uint32_t, ebx, 4);
                uint32_t sz = CALL(Vector_Size, esi);
                uint32_t mid = bbegin + sz * 4;
                CALL(Vector_CopyDwords, FIELD(uint32_t, ebx, 4), mid, FIELD(uint32_t, esi, 4));
                CALL(Vector_CopyDwordsTo, mid, FIELD(uint32_t, ebx, 8), FIELD(uint32_t, esi, 8));
                size_ebx = CALL(Vector_Size, ebx);
                FIELD(uint32_t, esi, 8) = FIELD(uint32_t, esi, 4) + size_ebx * 4;
            }
        }
    }

    CALL(Vector_AssignDwords, (uint32_t *)(edi - 0x380), (uint32_t *)(edi - 0x310));
    CALL(Vector_AssignDwords, (uint32_t *)(edi - 0x370), (uint32_t *)(edi - 0x300));

    FIELD(uint8_t, edi, -0x360) = FIELD(uint8_t, edi, -0x2f0);
    FIELD(uint8_t, edi, -0x35f) = FIELD(uint8_t, edi, -0x2ef);
    FIELD(uint8_t, edi, -0x35e) = FIELD(uint8_t, edi, -0x2ee);
    FIELD(uint8_t, edi, -0x35d) = FIELD(uint8_t, edi, -0x2ed);
    FIELD(uint32_t, edi, -0x35c) = FIELD(uint32_t, edi, -0x2ec);
    FIELD(uint32_t, edi, -0x358) = FIELD(uint32_t, edi, -0x2e8);
    FIELD(uint32_t, edi, -0x354) = FIELD(uint32_t, edi, -0x2e4);
    FIELD(uint32_t, edi, -0x350) = FIELD(uint32_t, edi, -0x2e0);
    FIELD(uint32_t, edi, -0x34c) = FIELD(uint32_t, edi, -0x2dc);
    return FIELD(uint32_t, edi, -0x2dc);
}
