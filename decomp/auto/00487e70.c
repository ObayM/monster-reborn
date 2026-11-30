#include "../decomp.h"

/* Sets up a duel dialog text window: builds the dialog path string, loads text and sizes the layout */
GAME_FN(0x487e70, THISCALL, void, sub_487e70, (uint32_t self, uint32_t arg1, uint32_t arg2)) {
    uint32_t A[4], B[4], out[4], R[4];
    uint8_t d1, d2;
    uint32_t edi, ebp, obj, len, s, r;
    const char *p;

    FIELD(uint32_t, self, 0x1c) = GAME_VAR(uint32_t, 0x5db570);
    FIELD(uint32_t, self, 0x20) = 0x12c;
    edi = self + 0x5c;
    CALL_THIS(0x40e960, (uint32_t)(uintptr_t)A, (uint32_t)(uintptr_t)"duel/dialog/dialog.txt" * 0 + 0x5ec7bc, (uint32_t)(uintptr_t)&d1);
    CALL_THIS(0x40e960, (uint32_t)(uintptr_t)B, 0x5eb5e0, (uint32_t)(uintptr_t)&d2);
    CALL_CDECL(0x40eed0, (uint32_t)(uintptr_t)out, (uint32_t)(uintptr_t)B, (uint32_t)(uintptr_t)A);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, edi, 0), 0), edi, out[0], out[1], out[2], out[3]);
    CALL_THIS(0x402850, (uint32_t)(uintptr_t)B, 1);
    CALL_THIS(0x402850, (uint32_t)(uintptr_t)A, 1);

    s = arg1;
    FIELD(uint32_t, self, 0x44) = arg2;
    if ((s & 0xfffe0000) == 0) {
        s = CALL_CDECL(0x402560, s);
    }
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 0x10), self, 0, 0);

    len = 0;
    p = (const char *)s;
    while (p[len] != 0) len++;
    CALL_THIS(0x412b10, self + 0x34, s, len);

    len = 0;
    p = (const char *)0x5ebe8c;
    while (p[len] != 0) len++;
    CALL_THIS(0x4028a0, self + 0x34, 0x5ebe8c, len);

    CALL_CDECL(0x41af00, (uint32_t)(uintptr_t)R);
    ebp = FIELD(uint32_t, self + 0x34, 4);
    if (ebp == 0) ebp = 0x5da40c;
    CALL_THIS(0x563110, R[1], ebp);
    obj = R[1];
    r = CALL_CDECL(0x40f650, 1);
    FIELD(uint32_t, obj, 0x1c) = r;
    FIELD(uint32_t, R[1], 4) = FIELD(uint32_t, self, 0x2c) - 8;
    FIELD(uint8_t, R[1], 0x58) = 1;
    CALL_THIS(0x5630f0, R[1], 0x12);
    edi = self + 0x48;
    FIELD(uint32_t, R[1], 0xc) = 8;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, edi, 0), 4), edi, R[1]);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, edi, 0), 0xc), edi);
    r = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, edi, 0), 8), edi);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, r, 0), 0x38), r, (uint32_t)(uintptr_t)&arg1, (uint32_t)(uintptr_t)&arg2);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 0x10), self, arg1, arg2 + 0xc);

    R[0] = 0x5da904;
    if (R[2]) {
        if (R[2] == (uint32_t)(uintptr_t)R) {
            if (R[1]) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, R[1], 0), 0), R[1], 1);
            }
        } else {
            FIELD(uint32_t, R[2], 0xc) = R[3];
            FIELD(uint32_t, R[3], 8) = R[2];
        }
    }
    FIELD(uint32_t, self, 0x14) = 0x100;
}
