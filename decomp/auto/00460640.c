#include "../pictures.h"

#define SELF(off) FIELD(int, self, off)
#define BOARD FIELD(uint8_t *, self, 0xc)
#define PRESSED(n) (uint8_t)CALL(Keys_IsPressed, BOARD + 0x410, n)
#define CLICKED(n) ((uint8_t)CALL_THIS(VIRTUAL(BOARD + 0x248, 0x2c), BOARD + 0x248) || PRESSED(n))
#define PLAY(sound) CALL(Janken_Send, self, sound)
#define MOVE_TO(x, y) CALL_THIS(AT_PointerGlide_StartIfKeysUsed, Pointer_Object, x, y)

static void draw_row(uint8_t *self, uint32_t dst)
{
    CALL(Janken_DrawBorders, self, dst);
    CALL(Janken_DrawReels, self, dst);
}

static void next_state(uint8_t *self)
{
    SELF(0xa8) = 0;
    SELF(0xa0)++;
}

static void draw_area(uint8_t *self, uint32_t dst)
{
    struct rect area = { SELF(0xec), SELF(0xf4), SELF(0xf0), SELF(0x100) };
    CALL(Janken_DrawHands, self, dst, &area);
}

/* the three-card shuffle screen: the reel spins, one is picked, they swap about, then the player guesses top or bottom */
GAME_FN(0x460640, THISCALL, void, Janken_Update, (uint8_t *self, uint32_t dst))
{
    int x, y;
    CALL_THIS(VIRTUAL(BOARD + 0x248, 4), BOARD + 0x248, &x, &y);
    int hover = x >= 0 && x < 800 && SELF(0xfc) <= y && y < SELF(0x100);

    switch (FIELD(uint32_t, self, 0xa0)) {
    case 0: {
        draw_row(self, dst);
        int speed = SELF(0xbc), ac = SELF(0xac), b4 = SELF(0xb4);
        speed += (speed < 0x200) * 0x10;
        SELF(0xbc) = speed;
        SELF(0xb4) = b4 + speed;
        SELF(0xac) = ac + speed;
        int time = SELF(0xa8);
        SELF(0xa8) = time + 1;
        if (time == 0) PLAY(0xfc64);
        if (SELF(0xa8) >= 0x20 && SELF(0xa4) > 0) {
            MOVE_TO(400, SELF(0xe4) / 2 + SELF(0xfc));
            SELF(0xc8) = -1;
            next_state(self);
        }
        break;
    }
    case 1: {
        if (SELF(0xa8) == 0) SELF(0xb0) = 0;
        SELF(0xa8) += SELF(0xa8) < 8;
        if (SELF(0xb0) == 0) SELF(0xc4) = hover ? (SELF(0xac) / 256 + x) / SELF(0xe0) : -1;
        draw_row(self, dst);
        int to = SELF(0xb0);
        if (to != 0) {
            int i = SELF(0xc0) + (SELF(0xc0) < 0x10);
            int from = SELF(0xac);
            SELF(0xc0) = i;
            int want = SELF(0xcc);
            SELF(0xac) = (from - to) * (0x10 - i) / (0x11 - i) + to;
            if (want >= 0) {
                int width = SELF(0xe0), at = SELF(0xb4) / 256 / width;
                SELF(0xc8) = at;
                if (at % 3 != want % 3)
                    do SELF(0xc8)++; while (SELF(0xc8) % 3 != want % 3);
                int target = SELF(0xc8) * width + width / 2 - 400;
                SELF(0xcc) = -1;
                SELF(0xa8) = 0;
                SELF(0xb8) = target << 8;
                SELF(0xa0)++;
            }
        } else {
            int speed = SELF(0xbc);
            SELF(0xbc) = hover ? speed - (speed > 0) * 0x10 : speed + (speed < 0x200) * 0x10;
            int round = SELF(0xe0) * 0x300;
            SELF(0xac) = (SELF(0xbc) + SELF(0xac)) % round + round;
            if (PRESSED(4) || PRESSED(3)) {
                if (SELF(0xc4) == -1) {
                    MOVE_TO(400, SELF(0xe4) / 2 + SELF(0xfc));
                } else {
                    int left = PRESSED(3);
                    int right = PRESSED(4);
                    int width = SELF(0xe0);
                    int at = width * (right - left + SELF(0xc4)) - SELF(0xac) / 256 + width / 2;
                    int top = SELF(0xe4) / 2 + SELF(0xfc);
                    if (at >= 0 && at < 800) MOVE_TO(at, top);
                }
            }
            if (hover && CLICKED(6)) {
                int target = SELF(0xc4) * SELF(0xe0) + SELF(0xe0) / 2 - 400;
                SELF(0xc0) = 0;
                SELF(0xb0) = target << 8;
                PLAY(0xfc65);
                CALL(Sound_Play, 0x10000000, 0);
            }
        }
        int round = SELF(0xe0) * 0x300;
        SELF(0xb4) = (SELF(0xb4) + 0x200) % round + round;
        break;
    }
    case 2: {
        int i = SELF(0xc0) + (SELF(0xc0) < 0x10), to = SELF(0xb0), from = SELF(0xac);
        SELF(0xc0) = i;
        SELF(0xac) = (from - to) * (0x10 - i) / (0x11 - i) + to;
        int j = SELF(0xa8) + (SELF(0xa8) < 0x10), to_y = SELF(0xb8), from_y = SELF(0xb4);
        SELF(0xa8) = j;
        SELF(0xb4) = (from_y - to_y) * (0x10 - j) / (0x11 - j) + to_y;
        draw_row(self, dst);
        if (SELF(0xa8) == 0x10) {
            SELF(0xa4) = 3;
            next_state(self);
        }
        break;
    }
    case 3:
        SELF(0xa8) += 0x10;
        draw_area(self, dst);
        draw_row(self, dst);
        if (SELF(0xa8) == 0) {
            SELF(0xc8) = -1;
            SELF(0xbc) = 0;
            SELF(0xa0) = 1;
            SELF(0xa8) = 0;
        }
        if (SELF(0xa8) == 0x100) {
            int at = SELF(0xc8), picked = SELF(0xc4);
            int turn = at > picked ? at - picked : 3 - (picked - at) % 3;
            next_state(self);
            SELF(0xd0) = turn % 3;
        }
        break;
    case 4:
        draw_area(self, dst);
        draw_row(self, dst);
        if (SELF(0xd0) == 0) {
            if (++SELF(0xa8) == 8) {
                SELF(0xa8) = -0x100;
                SELF(0xa0)--;
            }
        } else {
            int how = SELF(0xd0);
            if (++SELF(0xa8) == 0x20) next_state(self);
            if (SELF(0xa8) == 8) {
                int which = how == 1 ? SELF(0xc8) : SELF(0xc4);
                int card = (which % 3) * 5 + 0xd, n = card;
                uint32_t pic = picture(self + 0x10, &n);
                FIELD(uint8_t, pic, 0x7a) = 1;
                n = card;
                pic = picture(self + 0x10, &n);
                CALL(Surface_FadeRect, pic, 0xa0, 0);
            }
        }
        break;
    case 5:
        SELF(0xa8) += 0x10;
        draw_area(self, dst);
        CALL(Janken_DrawTurnChoice, self, dst);
        draw_row(self, dst);
        if (SELF(0xa8) >= 0x100) {
            if (SELF(0xd0) != 2) MOVE_TO(400, SELF(0xe4) / 2 + SELF(0xf4));
            next_state(self);
        }
        break;
    case 6:
        if (SELF(0xd0) != 2) {
            SELF(0xd8) = -1;
            if (SELF(0xec) <= x && x < SELF(0xf0)) {
                if (SELF(0xf4) <= y && y < SELF(0xf8)) SELF(0xd8) = GAME_VAR(int, ADDR(Duel_SetupSeat));
                if (SELF(0xfc) <= y && y < SELF(0x100)) SELF(0xd8) = GAME_VAR(int, ADDR(Duel_SetupSeat)) == 0;
            }
        }
        CALL(Janken_DrawTurnChoice, self, dst);
        draw_row(self, dst);
        if (SELF(0xd0) == 2) {
            if (SELF(0xd8) < 0) break;
        } else {
            if (PRESSED(1)) MOVE_TO(400, SELF(0xe4) / 2 + SELF(0xf4));
            else if (PRESSED(2)) MOVE_TO(400, SELF(0xe4) / 2 + SELF(0xfc));
            if (SELF(0xd8) < 0 || !CLICKED(6)) break;
            PLAY(0xfc66);
        }
        next_state(self);
        CALL(Sound_Play, 0x10000001, 0);
        break;
    case 7:
        SELF(0xa8) += 8;
        CALL(Janken_DrawTurnChoice, self, dst);
        draw_row(self, dst);
        if (SELF(0xa8) == 0x180) {
            PLAY(0xfc67);
        } else if (SELF(0xa8) > 0x180 && SELF(0xa4) >= 7) {
            GAME_VAR(int, ADDR(Duel_SetupOrder)) = SELF(0xd8);
            uint32_t screen = whole_screen(BOARD + 0x3a0);
            DRAW_PART(screen, dst, 0, 0, 0, 0);
            CALL(Transition_Start, BOARD + 0x38c, 0x2a, 0x10, 0, 0x100);
            CALL_THIS(VIRTUAL(FIELD(uint32_t, self, 4), 0), FIELD(uint32_t, self, 4), 3);
        }
        break;
    }

    if ((uint8_t)CALL(Janken_ReadNet, self)) return;
    uint32_t screen = whole_screen(BOARD + 0x3a0);
    DRAW_PART(screen, dst, 0, 0, 0, 0);
    screen = whole_screen(BOARD + 0x3b0);
    DRAW_PART(screen, dst, 0, 0, 0, 0);
    screen = whole_screen(BOARD + 0x3b0);
    CALL(Surface_FadeRect, screen, 0x80, 0);
    CALL(Transition_Start, BOARD + 0x38c, 0x2a, 0x10, 0, 0x100);
    CALL_THIS(VIRTUAL(FIELD(uint32_t, self, 4), 0), FIELD(uint32_t, self, 4), 4);
}
