#include "../pictures.h"

#define SELF(off) FIELD(int, self, off)
#define CENTRE_X GAME_VAR(int, ADDR(Screen_CentreX))
#define CENTRE_Y GAME_VAR(int, ADDR(Screen_CentreY))
#define BLIT(pic, spin, w, h, alpha) CALL(Sprite_DrawBlendedRotated, dst, pic, CENTRE_X, CENTRE_Y, spin, w, h, alpha)

/* the fusion animation: a title zooms in, symbols swirl out, the materials circle into the middle and the new card appears */
GAME_FN(0x4524f0, THISCALL, void, FusionEffect_Draw, (uint8_t *self, uint32_t dst))
{
    uint8_t *game = GAME_VAR(uint8_t *, ADDR(Game_Instance));
    int tick = SELF(0x14);
    uint32_t screen = whole_screen(game + 0x3b0);
    DRAW_PART(dst, screen, 0, 0, 0, 0);
    if (SELF(0x14) == 4) CALL(Sound_Play, 0x10000020, 0);

    int size, alpha;
    if (tick < 0x80) {
        SELF(0x18) -= (EASE(tick - 0x80) << 3) >> 16;
        alpha = (EASE(tick - 0x80) << 8) >> 16;
        size = tick << 9;
    } else if (tick < 0x180) {
        SELF(0x18) -= 8;
        size = 0x10000;
        alpha = 0x100;
    } else if (tick < 0x1c0) {
        SELF(0x18) -= 8;
        alpha = (EASE(tick * 2 - 0x100) << 8) >> 16;
        size = (0x1c0 - tick) << 10;
    } else {
        SELF(0x18) -= 8;
        size = 0;
        alpha = 0;
    }

    uint8_t *list = self + 0x38;
    int i = 1;
    uint32_t pic = picture(list, &i);
    BLIT(pic, SELF(0x18), size, size, alpha);
    if (SELF(0x14) == 0x180) CALL(Sound_Play, 0x10000021, 0);

    if (tick >= 0x180 && tick < 0x1c0) {
        i = 2;
        int flash = EASE(tick * 2 + 0x80) * 2 + 0x8000;
        int glow = EASE(tick * 2 - 0x100) >> 8;
        pic = picture(list, &i);
        BLIT(pic, SELF(0x18), flash, flash, glow);
    }

    int step = tick & ~0x1f;
    if (step > 0x100) step = 0x100;
    for (; step > 0; step -= 0x20) {
        if (tick - step >= 0x80) continue;
        int symbol = tick / 4 - step + tick;
        for (int j = 0; j < 0x800; j += 0x200, symbol++) {
            int symbol_pic = GAME_VAR(int, ADDR(Screen_SymbolPics) + symbol % 12 * 4);
            if (!symbol_pic) continue;
            int n = symbol_pic, angle = j / 4 + step * 2 - tick + SELF(0x18), radius = EASE(tick - step) >> 7, w, h;
            pic = picture(list, &n);
            PICTURE_SIZE(pic, &w, &h);
            int x = ((EASE(angle) * radius) >> 16) + CENTRE_X;
            int y = ((EASE(angle - 0x80) * radius) >> 16) + CENTRE_Y;
            n = symbol_pic;
            pic = picture(list, &n);
            DRAW_PICTURE(dst, pic, x - w / 2, y - h / 2, 0);
        }
    }

    int w = GAME_VAR(int, ADDR(CardArt_MiniWidth)), h = GAME_VAR(int, ADDR(CardArt_MiniHeight));
    if (tick < 0x20) {
        SELF(0x1c) = -0x80;
        int zoom_w = w * tick / 32, zoom_h = h * 2 - h * tick / 32;
        for (int material = 0; material < SELF(0x20); material++) {
            int angle = ((SELF(0x20) == 2) << 7) + material * 0x200 / SELF(0x20) + SELF(0x1c);
            int x = ((EASE(angle) << 8) >> 16) + CENTRE_X;
            int y = ((EASE(angle - 0x80) << 8) >> 16) + CENTRE_Y;
            int card = SELF(0x28 + material * 4);
            int zoom[2] = { zoom_w, zoom_h };
            pic = picture((void *)PICTURES, &card);
            DRAW_PART(dst, pic, x - zoom[0] / 2, y - zoom[1] / 2, 0, zoom);
        }
    } else if (tick < 0x80) {
        for (int material = 0; material < SELF(0x20); material++) {
            int angle = ((SELF(0x20) == 2) << 7) + material * 0x200 / SELF(0x20) + SELF(0x1c);
            int y = ((EASE(angle - 0x80) << 8) >> 16) + CENTRE_Y;
            int card = SELF(0x28 + material * 4);
            int x = ((EASE(angle) << 8) >> 16) + CENTRE_X;
            pic = picture((void *)PICTURES, &card);
            DRAW_PART(dst, pic, x - w / 2, y - h / 2, 0, 0);
        }
    } else if (tick < 0x180) {
        int *pull = &EASE((tick - 0x80) / 2);
        SELF(0x1c) += -1 - (((0x10000 - *pull) << 6) >> 16);
        for (int material = 0; material < SELF(0x20); material++) {
            int angle = ((SELF(0x20) == 2) << 7) + material * 0x200 / SELF(0x20) + SELF(0x1c);
            int radius = *pull >> 8;
            int x = ((EASE(angle) * radius) >> 16) + CENTRE_X;
            int y = ((EASE(angle - 0x80) * radius) >> 16) + CENTRE_Y;
            int card = SELF(0x28 + material * 4);
            pic = picture((void *)PICTURES, &card);
            DRAW_PART(dst, pic, x - w / 2, y - h / 2, 0, 0);
        }
    } else if (tick < 0x200) {
        int fade = (0x200 - tick) * 2;
        if (fade > 0xff) fade = 0xff;
        int card = SELF(0x24);
        pic = picture((void *)PICTURES, &card);
        DRAW_PART(dst, pic, CENTRE_X - w / 2, CENTRE_Y - h / 2, 0, 0);
        card = SELF(0x24);
        pic = picture((void *)PICTURES, &card);
        CALL_THIS(VIRTUAL(dst, 0xac), dst, pic, CENTRE_X - w / 2, CENTRE_Y - h / 2, fade, 0, 0, 0);
    } else {
        int card = SELF(0x24);
        pic = picture((void *)PICTURES, &card);
        DRAW_PART(dst, pic, CENTRE_X - w / 2, CENTRE_Y - h / 2, 0, 0);
    }

    CALL(Duel_PlaySizeCue, SELF(0x10), SELF(0x14));
    if (SELF(0x14) >= 0x280) {
        FIELD(uint8_t, self, 4) = 0;
        uint32_t panel = DuelTransition_Instance;
        if (panel) FIELD(uint8_t, panel, 5) = 0;
        CALL(DuelField_UpdateMusic);
    }
}
