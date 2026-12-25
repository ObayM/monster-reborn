#include "../decomp.h"

/* Loads the dialog pictures, sets the text and sizes the window. */
GAME_FN(0x487e70, THISCALL, void, Dialog_LoadText, (uint32_t self, uint32_t arg1, uint32_t arg2)) {
    uint32_t A[4], B[4], out[4], R[4];
    uint8_t d1, d2;
    uint32_t edi, ebp, obj, len, s, r;
    const char *p;

    FIELD(uint32_t, self, 0x1c) = GAME_VAR(uint32_t, 0x5db570);
    FIELD(uint32_t, self, 0x20) = 0x12c;
    edi = self + 0x5c;
    uint32_t a = CALL(String_Construct, A, STR(0x5ec7bc, "duel/dialog/dialog.txt"), &d1);
    uint32_t b = CALL(String_Construct, B, STR(0x5eb5e0, "Mege/y/"), &d2);
    CALL(String_Concat, out, b, a);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, edi, 0), 0), edi, out[0], out[1], out[2], out[3]);
    CALL(String_Tidy, (uint32_t)(uintptr_t)B, 1);
    CALL(String_Tidy, (uint32_t)(uintptr_t)A, 1);

    s = arg1;
    FIELD(uint32_t, self, 0x44) = arg2;
    if ((s & 0xfffe0000) == 0) {
        s = CALL(Dialog_Text, s);
    }
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 0x10), self, 0, 0);

    len = 0;
    p = (const char *)s;
    while (p[len] != 0) len++;
    CALL(String_AssignN, self + 0x34, s, len);

    len = 0;
    p = (const char *)STR(0x5ebe8c, "<HR>");
    while (p[len] != 0) len++;
    CALL(String_AppendN, self + 0x34, STR(0x5ebe8c, "<HR>"), len);

    CALL(TextLayout_CreateStyle, (uint32_t)(uintptr_t)R);
    ebp = FIELD(uint32_t, self + 0x34, 4);
    if (ebp == 0) ebp = ADDR(String_Empty);
    CALL(TextStyle_SetText, R[1], ebp);
    obj = R[1];
    r = CALL(Language_AdjustId, 1);
    FIELD(uint32_t, obj, 0x1c) = r;
    FIELD(uint32_t, R[1], 4) = FIELD(uint32_t, self, 0x2c) - 8;
    FIELD(uint8_t, R[1], 0x58) = 1;
    CALL(TextStyle_SetSize, R[1], 0x12);
    edi = self + 0x48;
    FIELD(uint32_t, R[1], 0xc) = 8;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, edi, 0), 4), edi, R[1]);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, edi, 0), 0xc), edi);
    r = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, edi, 0), 8), edi);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, r, 0), 0x38), r, (uint32_t)(uintptr_t)&arg1, (uint32_t)(uintptr_t)&arg2);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 0x10), self, arg1, arg2 + 0xc);

    R[0] = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    if (R[2]) {
        if (R[2] == (uint32_t)(uintptr_t)R) {
            if (R[1]) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, R[1], 0), 0), R[1], 1);
            }
        } else {
            /* aligned(1): the links are re-read even if the first store clips them */
            typedef uint32_t __attribute__((may_alias, aligned(1))) link_t;
            FIELD(link_t, R[2], 0xc) = R[3];
            FIELD(link_t, R[3], 8) = R[2];
        }
    }
    FIELD(uint32_t, self, 0x14) = 0x100;
}
