#include "../decomp.h"

/* Draws one line in a font small enough to fit. */
GAME_FN(0x45ac20, THISCALL, uint32_t, TextBox_DrawShrunk,
        (uint8_t *this_, uint8_t *p1, uint32_t p2, uint32_t *p3)) {
    uint32_t surf[25], *text = surf + 3;
    int32_t w, h;

    CALL(TextImage_Init, surf);
    CALL(TextLayout_SetUpFont, this_, text, p1, &p2);

    uint32_t n = FIELD(uint32_t, p1, 0x20);
    text[19] = 1;
    text[20] = 0;

    do {
        CALL(Font_SetHeight, text, n);
        CALL(Font_Measure, text, &w, &h);
        n--;
    } while (w >= FIELD(int32_t, p1, 4));

    CALL(TextImage_SetVertical, surf, *(uint8_t *)(this_ + 0x3b0));
    CALL(TextImage_Draw, surf);

    CALL(Blit_DispatchByMode, this_ + 0x3cc, surf, p3[0], p3[1], 0, 0, 0);
    CALL(Canvas_GetSize, surf[2], &w, &h);

    p3[2] = p3[0] + (uint32_t)w;
    p3[3] = (uint32_t)h + p3[1];
    surf[0] = ADDR(TextImage_Vtable);

    CALL(Font_Destruct, text);
    return CALL(CanvasRef_Destruct, surf);
}
