#include "../decomp.h"

/* copy-assign: copies scalar fields, two vectors (0x28, 0x38), a sub-object at 0x48, and trailing fields */
static uint32_t VecCount_459e20(uint8_t *v) {
    if (FIELD(uint32_t, v, 4) == 0) return 0;
    return (uint32_t)((int32_t)(FIELD(uint32_t, v, 8) - FIELD(uint32_t, v, 4)) >> 2);
}

GAME_FN(0x459e20, THISCALL, uint32_t, TextStyle_Assign, (uint8_t *self, uint8_t *other)) {
    uint8_t *esi, *edi;
    uint32_t a, b, eax;

    FIELD(uint32_t, self, 0x4) = FIELD(uint32_t, other, 0x4);
    FIELD(uint32_t, self, 0x8) = FIELD(uint32_t, other, 0x8);
    FIELD(uint32_t, self, 0xc) = FIELD(uint32_t, other, 0xc);
    FIELD(uint32_t, self, 0x10) = FIELD(uint32_t, other, 0x10);
    FIELD(uint32_t, self, 0x14) = FIELD(uint32_t, other, 0x14);
    FIELD(uint32_t, self, 0x18) = FIELD(uint32_t, other, 0x18);
    FIELD(uint32_t, self, 0x1c) = FIELD(uint32_t, other, 0x1c);
    FIELD(uint32_t, self, 0x20) = FIELD(uint32_t, other, 0x20);
    FIELD(uint32_t, self, 0x24) = FIELD(uint32_t, other, 0x24);

    edi = other + 0x28;
    esi = self + 0x28;
    if (esi != edi) {
        a = VecCount_459e20(edi);
        b = VecCount_459e20(esi);
        if (a > b) {
            a = CALL(Vector_Size, edi);
            b = CALL(Vector_Capacity, esi);
            if (a > b) {
                CALL_THIS(AT_Vector8_DestroyNothing, esi, FIELD(uint32_t, esi, 4), FIELD(uint32_t, esi, 8));
                CALL(Mem_Free, FIELD(uint32_t, esi, 4));
                int32_t n = (int32_t)CALL(Vector_Size, edi);
                if (n < 0) n = 0;
                eax = CALL(Mem_Alloc, (uint32_t)n << 2);
                FIELD(uint32_t, esi, 4) = eax;
                eax = CALL_THIS(AT_Vector_CopyDwordsTo, esi, FIELD(uint32_t, edi, 4), FIELD(uint32_t, edi, 8), eax);
                FIELD(uint32_t, esi, 8) = eax;
                FIELD(uint32_t, esi, 0xc) = eax;
            } else {
                uint32_t mid = FIELD(uint32_t, edi, 4);
                eax = CALL(Vector_Size, esi);
                mid = mid + eax * 4;
                CALL(Vector_CopyDwords, FIELD(uint32_t, edi, 4), mid, FIELD(uint32_t, esi, 4));
                CALL_THIS(AT_Vector_CopyDwordsTo, esi, mid, FIELD(uint32_t, edi, 8), FIELD(uint32_t, esi, 8));
                eax = CALL(Vector_Size, edi);
                FIELD(uint32_t, esi, 8) = FIELD(uint32_t, esi, 4) + eax * 4;
            }
        } else {
            uint32_t *src = (uint32_t *)FIELD(uint32_t, edi, 4);
            uint32_t *end = (uint32_t *)FIELD(uint32_t, edi, 8);
            uint32_t *dst = (uint32_t *)FIELD(uint32_t, esi, 4);
            while (src != end) {
                *dst = *src;
                src++;
                dst++;
            }
            eax = CALL(Vector_Size, edi);
            FIELD(uint32_t, esi, 8) = FIELD(uint32_t, esi, 4) + eax * 4;
        }
    }

    edi = other + 0x38;
    esi = self + 0x38;
    if (esi != edi) {
        a = CALL(Vector_Size, edi);
        b = CALL(Vector_Size, esi);
        if (a > b) {
            a = CALL(Vector_Size, edi);
            b = CALL(Vector_Capacity, esi);
            if (a > b) {
                CALL_THIS(AT_Vector8_DestroyNothing, esi, FIELD(uint32_t, esi, 4), FIELD(uint32_t, esi, 8));
                CALL(Mem_Free, FIELD(uint32_t, esi, 4));
                int32_t n = (int32_t)CALL(Vector_Size, edi);
                if (n < 0) n = 0;
                eax = CALL(Mem_Alloc, (uint32_t)n << 2);
                FIELD(uint32_t, esi, 4) = eax;
                eax = CALL_THIS(AT_Vector_CopyDwordsTo, esi, FIELD(uint32_t, edi, 4), FIELD(uint32_t, edi, 8), eax);
                FIELD(uint32_t, esi, 8) = eax;
                FIELD(uint32_t, esi, 0xc) = eax;
                goto after_vec2;
            }
            uint32_t mid = FIELD(uint32_t, edi, 4);
            eax = CALL(Vector_Size, esi);
            mid = mid + eax * 4;
            CALL(Vector_CopyDwords, FIELD(uint32_t, edi, 4), mid, FIELD(uint32_t, esi, 4));
            CALL_THIS(AT_Vector_CopyDwordsTo, esi, mid, FIELD(uint32_t, edi, 8), FIELD(uint32_t, esi, 8));
        } else {
            eax = CALL(Vector_CopyDwords, FIELD(uint32_t, edi, 4), FIELD(uint32_t, edi, 8), FIELD(uint32_t, esi, 4));
            CALL_THIS(AT_Vector8_DestroyNothing, esi, eax, FIELD(uint32_t, esi, 8));
        }
        eax = CALL(Vector_Size, edi);
        FIELD(uint32_t, esi, 8) = FIELD(uint32_t, esi, 4) + eax * 4;
    }
after_vec2:
    CALL(Vector_AssignDwords, self + 0x48, other + 0x48);
    FIELD(uint8_t, self, 0x58) = FIELD(uint8_t, other, 0x58);
    FIELD(uint8_t, self, 0x59) = FIELD(uint8_t, other, 0x59);
    FIELD(uint8_t, self, 0x5a) = FIELD(uint8_t, other, 0x5a);
    FIELD(uint8_t, self, 0x5b) = FIELD(uint8_t, other, 0x5b);
    FIELD(uint32_t, self, 0x5c) = FIELD(uint32_t, other, 0x5c);
    FIELD(uint32_t, self, 0x60) = FIELD(uint32_t, other, 0x60);
    FIELD(uint32_t, self, 0x64) = FIELD(uint32_t, other, 0x64);
    FIELD(uint32_t, self, 0x68) = FIELD(uint32_t, other, 0x68);
    FIELD(uint32_t, self, 0x6c) = FIELD(uint32_t, other, 0x6c);
    return (uint32_t)self;
}
