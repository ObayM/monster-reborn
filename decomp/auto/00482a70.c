#include "../decomp.h"

typedef struct StrObj16 {
    uint32_t f0; /* 0x00 */
    uint32_t f1; /* 0x04 */
    uint32_t f2; /* 0x08 */
    uint32_t f3; /* 0x0c */
} StrObj16;
_Static_assert(offsetof(StrObj16, f0) == 0 && offsetof(StrObj16, f1) == 4 &&
               offsetof(StrObj16, f2) == 8 && offsetof(StrObj16, f3) == 0xc,
               "StrObj16");

static void ReleaseRef_482a70(uint32_t p) {
    uint8_t *pc;
    uint8_t ch;
    if (p == 0) return;
    pc = (uint8_t *)(p - 1);
    ch = *pc;
    if (ch == 0 || ch == 0xff) {
        CALL_CDECL(0x54a2d0, (uint32_t)pc);
    } else {
        *pc = (uint8_t)(ch - 1);
    }
}

/* reads a registry value using a key opened from a by-value refcounted object argument, then releases argument refs */
GAME_FN(0x482a70, THISCALL, int32_t, RegKey_QueryValue_482a70,
        (uint32_t self, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4,
         uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8, uint32_t p9))
{
    StrObj16 src;
    StrObj16 temp;
    uint32_t a, b, c;
    uint32_t namePtr;
    int32_t status;

    src.f0 = p1;
    src.f1 = p2;
    src.f2 = p3;
    src.f3 = p4;
    b = 4;
    a = 4;
    c = (uint32_t)&temp;

    CALL_THIS(0x448b00, &temp, &src);
    CALL_THIS(0x482440, self, temp.f0, temp.f1, temp.f2, temp.f3, &c);

    namePtr = p6 ? p6 : (uint32_t)0x5da40c;
    status = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da010),
                               c, namePtr, 0, &b, p9, &a);

    ReleaseRef_482a70(p2);
    p2 = 0;
    p3 = 0;
    p4 = 0;
    ReleaseRef_482a70(p6);

    (void)p5;
    (void)p7;
    (void)p8;
    return status;
}
