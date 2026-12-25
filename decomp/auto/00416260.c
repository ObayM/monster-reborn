#include "../pictures.h"

/* draws the start of a duel: the character slides in over the picture of the table, then the lamp above and the name in a corner */
/* the layout's position of picture i: 1000 times how far across, plus how far down */
#define OFFSET(i) FIELD(int, FIELD(uint32_t, self, 0x24), (i) * 8 + 4)
GAME_FN(0x416260, THISCALL, void, BustUpResult_Draw, (uint8_t *self, uint32_t dst))
{
    uint32_t table = whole_screen(GAME_VAR(uint8_t *, ADDR(Game_Instance)) + 0x38c + 0x24);
    uint8_t *list = self + 0x1c;
    int time = FIELD(int, self, 0x10), i, w, h;

    DRAW_PART(dst, table, 0, 0, 0, 0);
    if (FIELD(int, self, 0x10) >= 0x40) {
        int to = OFFSET(3), x, y = to % 1000;
        PICTURE_SIZE(CALL(ImageList_Get, list, 3), &w, &h);
        time = FIELD(int, self, 0x10) - 0x40;
        if (time > 32) time = 32;
        if (OFFSET(0) / 1000 & 1) x = to / 1000 - (time * w >> 5) + w;
        else x = to / 1000 + (time * w >> 5) - w;
        i = 3;
        uint32_t pic = picture(list, &i);
        CALL_THIS(VIRTUAL(dst, 0x4c), dst, pic, x, y, 0, 0, 0);
        int phase = FIELD(int, self, 0x10) / 8;
        if (FIELD(int, self, 0x10) >= 0x60 && phase & 3) {
            const int *lamps = (const int *)ADDR(BustUpResult_LampOrder);
            int at;
            if (phase / 4 % 8 == 0 && (at = OFFSET(lamps[phase & 3] + 4))) {
                i = lamps[phase & 3] + 4;
                pic = picture(list, &i);
                DRAW_PART(dst, pic, at / 1000 + x, at % 1000 + y, 0, 0);
            }
            if (FIELD(int, self, 0x10) < 0x10000 && (at = OFFSET(lamps[phase & 3] + 6))) {
                i = lamps[phase & 3] + 6;
                pic = picture(list, &i);
                DRAW_PART(dst, pic, at / 1000 + x, at % 1000 + y, 0, 0);
            }
        }
    }

    if (FIELD(int, self, 0x10) > 0x60) {
        int x, y;
        i = 2;
        PICTURE_SIZE(picture(list, &i), &w, &h);
        switch (OFFSET(2)) {   /* the corner */
        case 1: x = 0; y = 0; break;
        case 2: x = 800 - w; y = 0; break;
        case 3: x = 0; y = 600 - h; break;
        case 4: x = 800 - w; y = 600 - h; break;
        default: x = y = i;
        }
        time = FIELD(int, self, 0x10) - 0x60;
        if (time > 0x40) time = 0x40;
        int hidden = w - ((int)((uint32_t)EASE(time * 2 - 0x80) * w) >> 16);
        x += w / 2 + x < 400 ? -hidden : hidden;
        i = 2;
        uint32_t pic = picture(list, &i);
        CALL_THIS(VIRTUAL(dst, 0x4c), dst, pic, x, y, 0, 0, 0);
    }

    if (FIELD(int, self, 0x10) >= 0x10080) {
        self[4] = 0;
        uint32_t next = DuelTransition_Instance;
        if (next) FIELD(uint8_t, next, 5) = 0;
    }
}
