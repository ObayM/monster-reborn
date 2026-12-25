#include "../types/attack_display.h"
#include "../pictures.h"

struct point { int x, y; };

#define NOT_ON_SCREEN (~Duel_Seats & 1)
/* where a line that goes (x, y) to the right and up points: 0x200 is a full turn */
#define ANGLE(x, y, half_turn) (int)(int64_t)(atan2l(x, y) * GAME_VAR(double, half_turn) / Math_Pi)
#define TURN ADDR(Sprite_Turn)        /* 256 */
#define TURN_BACK ADDR(Sprite_TurnBack)   /* -256 */
#define DRAW_TURNED(which, x, y, angle, size, alpha) CALL(Sprite_DrawBlendedRotated, dst, which, x, y, angle, size, size, alpha)

static struct point screen_pos(int player, int place)
{
    uint64_t at = CALL64(Place_GetScreenPos, player, 0, place);
    return (struct point){ (uint32_t)at, at >> 32 };
}

static uint32_t sword(AttackDisplay *self, int i)
{
    return picture(&self->pictures, &i);
}

static void draw_sword(AttackDisplay *self, uint32_t dst, int x, int y, int angle)
{
    uint32_t pic = sword(self, 0);
    CALL(Sprite_DrawRotScaled, dst, pic, x, y, angle, 0x10000, 0x10000, 0);
}

/* the swords on monsters that can attack, the one that points at the mouse, and its flight to the target */
GAME_FN(0x4142c0, THISCALL, void, AttackDisplay_Draw, (AttackDisplay *self, uint32_t dst))
{
    struct point to = { 0, 0 }, from;
    if (self->state) {
        if (self->target_place >= 0) {
            to = screen_pos(self->target_player, self->target_place);
        } else {
            int up = self->player != (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1);
            to = (struct point){ GAME_VAR(int, 0x5db570), up ? 0x218 : 0x40 };
        }
        for (int i = 0; i < 5; i++) {
            struct point at = screen_pos(self->player, i);
            if (!(uint16_t)CALL(Card_IdAt, self->player, 0, i) || !(uint8_t)CALL(CardViews_IsSettled, self->player, 0, i)) continue;
            if (self->state > 2 && self->state < 6 && i == self->place || !CALL(Monster_CanAttack, self->player, i, 1)) continue;
            uint32_t pic = sword(self, 0);
            DRAW_TURNED(pic, at.x, at.y, (self->player == NOT_ON_SCREEN) << 8, 0x10000, 0xa0);
        }
    }
    switch (self->state) {
    case 3: {
        int x, y;
        from = screen_pos(self->player, self->place);
        CALL_THIS(VIRTUAL(Mouse_Object, 4), Mouse_Object, &x, &y);
        draw_sword(self, dst, from.x, from.y,
                   ANGLE(x - from.x, from.y - y, TURN) * (self->timer > 0x80 ? 0x80 : self->timer) / 0x80);
        return;
    }
    case 4: {
        int t, angle;
        from = screen_pos(self->player, self->place);
        t = self->timer;
        if (t <= 0x80) {
            if (self->target_player == NOT_ON_SCREEN)
                angle = ANGLE(to.x - from.x, from.y - to.y, TURN) * self->timer / 0x80;
            else
                angle = 0x100 + ANGLE(to.x - from.x, to.y - from.y, TURN_BACK) * self->timer / 0x80;
            draw_sword(self, dst, from.x, from.y, angle);
            return;
        }
        if (t == 0x90) CALL(Sound_Play, 0x10000006, 0);
        t = self->timer;
        if (t < 0x100) {
            int done = 0x100 - (EASE(t - 0x80) >> 8), left = 0x100 - done;
            int x = (left * from.x + done * to.x) / 0x100;
            int y = (done * to.y + left * from.y) / 0x100;
            draw_sword(self, dst, x, y, ANGLE(to.x - x, y - to.y, TURN));
        } else if (t < 0x200) {
            int alpha = (0x200 - t) * 2, size = (t - 0x100) << 9;
            uint32_t pic = sword(self, 2);
            DRAW_TURNED(pic, to.x, to.y, 0, size, alpha);
            angle = ANGLE(to.x - from.x, from.y - to.y, TURN);
            pic = sword(self, 1);
            DRAW_TURNED(pic, to.x, to.y, angle, 0x10000, alpha);
        }
        return;
    }
    case 6: {
        if (self->timer >= 0x100) return;
        int w, h, i = 3, t;
        to = screen_pos(self->target_player, self->target_place);
        int width = CardArt_MiniWidth, height = CardArt_MiniHeight;
        if (FIELD(uint8_t, &self->flags[self->player == 0], 0) & 1) {
            int was = width;
            width = height;
            height = was;
        }
        uint32_t pic = picture(&self->pictures, &i);
        PICTURE_SIZE(pic, &w, &h);
        t = self->timer;
        int x = to.x - width / 2, y = to.y - height / 2;
        struct rect part = { x, y, x + width, y + height };
        x = ((to.x + width / 2) * (0x100 - t) + (x - w) * t) / 0x100;
        y = to.y - h / 2;
        i = 3;
        pic = picture(&self->pictures, &i);
        CALL_THIS(VIRTUAL(dst, 0x9c), dst, pic, x, y, 0, 0, &part);
    }
    }
}
