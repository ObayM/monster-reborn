#include "../decomp.h"

/* Builds a text sample buffer, renders it, and stores the measured rectangle into arg3. */
GAME_FN(0x45ac20, THISCALL, uint32_t, sub_45ac20,
        (uint8_t *this_, uint8_t *p1, uint32_t p2, uint32_t *p3)) {
    uint32_t surf[25], *text = surf + 3;
    int32_t w, h;

    CALL(TextImage_Init, surf);
    CALL(sub_45aab0, this_, text, p1, &p2);

    uint32_t n = FIELD(uint32_t, p1, 0x20);
    text[19] = 1;
    text[20] = 0;

    do {
        CALL(sub_544b20, text, n);
        CALL(Font_Measure, text, &w, &h);
        n--;
    } while (w >= FIELD(int32_t, p1, 4));

    CALL(TextImage_SetVertical, surf, *(uint8_t *)(this_ + 0x3b0));
    CALL(TextImage_Draw, surf);

    CALL(Blit_DispatchByMode, this_ + 0x3cc, surf, p3[0], p3[1], 0, 0, 0);
    CALL(sub_4977d0, surf[2], &w, &h);

    p3[2] = p3[0] + (uint32_t)w;
    p3[3] = (uint32_t)h + p3[1];
    surf[0] = 0x5db48c;

    CALL(StrPair_Destroy, text);
    return CALL(sub_4969f0, surf);
}
