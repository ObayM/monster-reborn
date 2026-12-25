#include "../pictures.h"

/* draws the window with up to five cards, each with its marks, attack and defence; while it opens, just its scaled background */
GAME_FN(0x43b280, THISCALL, void, DuelList_Draw, (uint8_t *self, uint32_t dst))
{
    int i = self[0x1fc], opening = FIELD(int, self, 0x14);
    if (opening) {
        uint32_t from = FIELD(uint32_t, self, 0x38);
        uint64_t at = CALL64(Place_GetScreenPos, FIELD(uint32_t, self, 0x34), from >= 1 && from <= 4 ? from + 0xb : -1u, 0);
        int px = (int)at, py = (int)(at >> 32);
        opening = FIELD(int, self, 0x14);
        int scale = EASE((opening > 0 ? 0x100 - opening : opening + 0x100) / 2 - 0x80) >> 8;
        int x = (FIELD(int, self, 0x1c) - px) * scale / 256 + px, y = (FIELD(int, self, 0x20) - py) * scale / 256 + py;
        int size[2] = { FIELD(int, self, 0x2c) * scale / 256, FIELD(int, self, 0x30) * scale / 256 };
        uint32_t pic = picture(self + 0x40, &i);
        DRAW_FADED(dst, pic, x - size[0] / 2, y - size[1] / 2, scale, 0, size);
        return;
    }
    int x = FIELD(int, self, 0x1c) - FIELD(int, self, 0x2c) / 2, y = FIELD(int, self, 0x20) - FIELD(int, self, 0x30) / 2;
    uint32_t pic = picture(self + 0x40, &i);
    CALL_THIS(VIRTUAL(dst, 0x4c), dst, pic, x, y, 0, 0, 0);
    uint8_t *button = self + 0x1c0;
    CALL_THIS(VIRTUAL(button, 4), button, FIELD(uint32_t, self, 0x1c), FIELD(uint32_t, self, 0x20));
    CALL_THIS(VIRTUAL(button, 0x14), button, dst);
    uint32_t first = CALL_THIS(VIRTUAL(button, 0x2c), button);

    struct { uint32_t vtable, digits; int width; } text;
    char unused[4];
    text.vtable = ADDR(NumberFont_Vtable);
    if (!NumberFont_Users++) {
        uint8_t *font = (uint8_t *)(uintptr_t)CALL(Mem_Alloc, 0x8c);
        if (font) {
            CALL(ImageList_Construct, font);
            CALL(Vector_ConstructWithAlloc, font + 0x7c, &unused[0]);
            FIELD(uint32_t, font, 0) = ADDR(Layout_Vtable);
        }
        GAME_VAR(uint8_t *, ADDR(NumberFont_Pictures)) = font;
        CALL(ImageList_LoadGameFile, font, STR(0x5eb7d4, "duel/font/number.txt"));
    }
    text.digits = 0;
    text.width = 10;
    uint8_t *marks = self + 0xcc;
    for (int n = 0; n < 5; n++) {
        uint32_t *slot = &FIELD(uint32_t, self, 0x15c + n * 0x10), card = first + n;
        if (!*slot) continue;
        int room[2], w, h, *spot = (int *)CALL(DuelList_GetSlotPos, self, room, n), at[2] = { spot[0], spot[1] };
        uint32_t id = CALL(DuelList_GetCard, self, card);
        int flags = CALL(DuelList_GetMark, self, card);
        int mark = FIELD(uint32_t, self, 0x38) == 0x29 || flags & 0x800 ? 1 : 0;
        pic = picture(marks, &mark);
        PICTURE_SIZE(pic, &w, &h);
        DRAW_PICTURE(dst, pic, at[0] - w / 2, -(h / 2) - GAME_VAR(int, ADDR(CardArt_MiniHeight)) / 2 + at[1] - 8, 0);
        mark = 2;
        pic = picture(marks, &mark);
        PICTURE_SIZE(pic, &w, &h);
        flags &= ~0x800;
        x = at[0] - (int)CALL(Bits_Count, flags) * w / 2;
        for (int k = 2; flags; k++, flags >>= 1) {
            if (!(flags & 1)) continue;
            int tall = GAME_VAR(int, ADDR(CardArt_MiniHeight));
            mark = k;
            pic = picture(marks, &mark);
            DRAW_PICTURE(dst, pic, x, -(h / 2) - tall / 2 + at[1] - 8, 0);
            x += w;
        }
        if (FIELD(uint8_t, CALL(CardView_GetSpot, *slot, &unused[2]), 1) & 0x80 && CALL(Card_IsMonster, id)) {
            text.digits = CALL(ImageList_Get, (uint32_t)NumberFont_Pictures, 0);
            int width = FIELD(int, FIELD(uint32_t, (uint32_t)NumberFont_Pictures, 8), 4);
            text.width = width ? width : 10;
            y = GAME_VAR(int, ADDR(CardArt_MiniHeight)) / 2 + at[1] + 4;
            CALL(NumberFont_DrawDigit, &text, dst, at[0] + 3, y, 10, 0);
            guest_shift(-8);
            uint32_t value = CALL(Card_Attack, id) & 0xffff;
            guest_shift(8);
            CALL(NumberFont_Draw, &text, dst, at[0] - 3, y, value, 0, 0);
            guest_shift(-8);
            value = CALL(Card_Defense, id) & 0xffff;
            guest_shift(8);
            CALL(NumberFont_Draw, &text, dst, at[0] + 0x1b, y, value, 0, 0);
        }
        CALL_THIS(VIRTUAL(*slot, 0x10), *slot, id);
        FIELD(uint16_t, *slot, 0x24) = (FIELD(uint16_t, *slot, 0x24) & ~0x3fc0) | (card << 6 & 0x3fc0);
        FIELD(uint8_t, *slot, 0x20) = 1;
        CALL_THIS(VIRTUAL(*slot, 0xc), *slot, dst);
        FIELD(uint8_t, *slot, 0x20) = 0;
        if ((int)CALL(DuelList_GetCount, self) <= 1) continue;
        int kind = FIELD(int, self, 0x38);
        if (kind <= 6 || kind >= 0x28 || !CALL(Selection_GetNumber, card)) continue;
        mark = 7;
        text.digits = picture((void *)(uintptr_t)(uint32_t)NumberFont_Pictures, &mark);
        int width = FIELD(int, FIELD(uint32_t, (uint32_t)NumberFont_Pictures, 8), 0x3c);
        text.width = width ? width : 10;
        guest_shift(-8);
        uint32_t order = CALL(Selection_GetNumber, card);
        guest_shift(8);
        CALL(NumberFont_DrawCentered, &text, dst, at[0], at[1], order, 0, 0);
    }
    text.vtable = ADDR(NumberFont_Vtable);
    if (!--NumberFont_Users) {
        uint32_t font = (uint32_t)NumberFont_Pictures;
        if (font) {
            CALL_THIS(VIRTUAL(font, 0x34), font, 1);
            NumberFont_Pictures = (Layout *)(0);
        }
    }
}
