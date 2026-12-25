#include "../decomp.h"

/* lays out text for a param_2 object, measures it, and writes the right/bottom extents into the param_4 rect */
GAME_FN(0x45b400, THISCALL, uint32_t, TextBox_DrawFitted, (uint32_t self, uint32_t p2, uint32_t p3, uint32_t *p4)) {
    uint32_t L[32];
    uint32_t A = (uint32_t)&L[5];
    uint32_t B = (uint32_t)&L[8];
    uint32_t pw = (uint32_t)&L[3];
    uint32_t ph = (uint32_t)&L[4];
    uint32_t str;
    int32_t esi;

    CALL(TextImage_Init, A);
    str = FIELD(uint32_t, p3, 4);
    if (str == 0) str = ADDR(String_Empty);
    CALL(TextLayout_SetUpFont, self, B, p2, str);
    L[28] = 0;
    esi = FIELD(int32_t, p2, 0x20);
    L[27] = 1;
    CALL(Font_SetHeight, B, esi);
    CALL(Font_Measure, B, pw, ph);
    for (;;) {
        esi--;
        if (esi == 1) break;
        if ((int32_t)L[3] < FIELD(int32_t, p2, 4)) break;
        CALL(Font_SetHeight, B, esi);
        CALL(Font_Measure, B, pw, ph);
    }
    CALL(TextImage_SetVertical, A, (uint32_t)FIELD(uint8_t, self, 0x3b0));
    CALL(TextImage_Draw, A);
    CALL(Blit_DispatchByMode, self + 0x3cc, A, p4[0], p4[1], 0, 0, 0);
    CALL(Canvas_GetSize, L[7], pw, ph);
    p4[2] = p4[0] + L[3];
    p4[3] = p4[1] + L[4];
    L[5] = ADDR(TextImage_Vtable);
    CALL(Font_Destruct, B);
    return CALL(CanvasRef_Destruct, A);
}
