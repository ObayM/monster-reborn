#include "../pictures.h"

/* draws the window with up to five cards, each with its marks, attack and defence; while it opens, just its scaled background */
GAME_FN(0x43b280, THISCALL, void, Window_Draw_43b280, (uint8_t *self, uint32_t dst))
{
    int i = self[0x1fc], opening = FIELD(int, self, 0x14);
    if (opening) {
        uint32_t from = FIELD(uint32_t, self, 0x38);
        uint64_t at = CALL_CDECL64(0x45c140, FIELD(uint32_t, self, 0x34), from >= 1 && from <= 4 ? from + 0xb : -1u, 0);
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
    text.vtable = 0x5da720;
    if (!GAME_VAR(uint32_t, 0x5f33e8)++) {
        uint8_t *font = (uint8_t *)(uintptr_t)CALL_CDECL(0x54a1d0, 0x8c);
        if (font) {
            CALL_THIS(0x413890, font);
            CALL_THIS(0x486050, font + 0x7c, &unused[0]);
            FIELD(uint32_t, font, 0) = 0x5da45c;
        }
        GAME_VAR(uint8_t *, 0x5f33ec) = font;
        CALL_THIS(0x413db0, font, 0x5eb7d4);
    }
    text.digits = 0;
    text.width = 10;
    uint8_t *marks = self + 0xcc;
    for (int n = 0; n < 5; n++) {
        uint32_t *slot = &FIELD(uint32_t, self, 0x15c + n * 0x10), card = first + n;
        if (!*slot) continue;
        int room[2], w, h, *spot = (int *)CALL_THIS(0x43aba0, self, room, n), at[2] = { spot[0], spot[1] };
        uint32_t id = CALL_THIS(0x43ab40, self, card);
        int flags = CALL_THIS(0x43ab70, self, card);
        int mark = FIELD(uint32_t, self, 0x38) == 0x29 || flags & 0x800 ? 1 : 0;
        pic = picture(marks, &mark);
        PICTURE_SIZE(pic, &w, &h);
        DRAW_PICTURE(dst, pic, at[0] - w / 2, -(h / 2) - GAME_VAR(int, 0x5f3008) / 2 + at[1] - 8, 0);
        mark = 2;
        pic = picture(marks, &mark);
        PICTURE_SIZE(pic, &w, &h);
        flags &= ~0x800;
        x = at[0] - (int)CALL_CDECL(0x43b9d0, flags) * w / 2;
        for (int k = 2; flags; k++, flags >>= 1) {
            if (!(flags & 1)) continue;
            int tall = GAME_VAR(int, 0x5f3008);
            mark = k;
            pic = picture(marks, &mark);
            DRAW_PICTURE(dst, pic, x, -(h / 2) - tall / 2 + at[1] - 8, 0);
            x += w;
        }
        if (FIELD(uint8_t, CALL_THIS(0x418b50, *slot, &unused[2]), 1) & 0x80 && CALL_CDECL(0x402690, id)) {
            text.digits = CALL_THIS(0x417f40, GAME_VAR(uint32_t, 0x5f33ec), 0);
            int width = FIELD(int, FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f33ec), 8), 4);
            text.width = width ? width : 10;
            y = GAME_VAR(int, 0x5f3008) / 2 + at[1] + 4;
            CALL_THIS(0x480280, &text, dst, at[0] + 3, y, 10, 0);
            guest_shift(-8);
            uint32_t value = CALL_CDECL(0x4027b0, id) & 0xffff;
            guest_shift(8);
            CALL_THIS(0x4803c0, &text, dst, at[0] - 3, y, value, 0, 0);
            guest_shift(-8);
            value = CALL_CDECL(0x402800, id) & 0xffff;
            guest_shift(8);
            CALL_THIS(0x4803c0, &text, dst, at[0] + 0x1b, y, value, 0, 0);
        }
        CALL_THIS(VIRTUAL(*slot, 0x10), *slot, id);
        FIELD(uint16_t, *slot, 0x24) = (FIELD(uint16_t, *slot, 0x24) & ~0x3fc0) | (card << 6 & 0x3fc0);
        FIELD(uint8_t, *slot, 0x20) = 1;
        CALL_THIS(VIRTUAL(*slot, 0xc), *slot, dst);
        FIELD(uint8_t, *slot, 0x20) = 0;
        if ((int)CALL_THIS(0x43ab10, self) <= 1) continue;
        int kind = FIELD(int, self, 0x38);
        if (kind <= 6 || kind >= 0x28 || !CALL_CDECL(0x40cc90, card)) continue;
        mark = 7;
        text.digits = picture((void *)(uintptr_t)GAME_VAR(uint32_t, 0x5f33ec), &mark);
        int width = FIELD(int, FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f33ec), 8), 0x3c);
        text.width = width ? width : 10;
        guest_shift(-8);
        uint32_t order = CALL_CDECL(0x40cc90, card);
        guest_shift(8);
        CALL_THIS(0x480690, &text, dst, at[0], at[1], order, 0, 0);
    }
    text.vtable = 0x5da720;
    if (!--GAME_VAR(uint32_t, 0x5f33e8)) {
        uint32_t font = GAME_VAR(uint32_t, 0x5f33ec);
        if (font) {
            CALL_THIS(VIRTUAL(font, 0x34), font, 1);
            GAME_VAR(uint32_t, 0x5f33ec) = 0;
        }
    }
}
