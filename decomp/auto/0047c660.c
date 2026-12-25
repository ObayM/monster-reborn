#include "../pictures.h"

/* draws a player's life points: the number that's flying off it, the bar, the digits, and with 44b970 the time that's left */
GAME_FN(0x47c660, THISCALL, uint32_t, LifeDisplay_Draw, (uint8_t *self, uint32_t dst))
{
#define NUMBERS GAME_VAR(uint8_t *, ADDR(NumberFont_Pictures))
#define OFFSET(list, i) FIELD(int, FIELD(uint32_t, list, 8), (i) * 8 + 4)   /* 1000 times how far across, plus how far down */
    uint8_t *list = FIELD(uint8_t *, self, 0x10) + 0x80, *number = self + 0x14;
    int mine = FIELD(int, self, 0x20) == (~Duel_Seats & 1), i, w, h, offset;
    uint32_t pic;
    if (FIELD(int, self, 0x28)) {
        int place = FIELD(int, self, 0x2c);
        uint64_t at = CALL64(Place_GetScreenPos, FIELD(uint32_t, self, 0x20), place < 0 ? 5 : place, place < 0 ? 2 : 0);
        i = FIELD(int, self, 0x28) > 0 ? 7 : 6;
        FIELD(uint32_t, number, 4) = CALL(ImageList_Get, NUMBERS, i);
        int gap = OFFSET(NUMBERS, i);
        FIELD(int, number, 8) = gap;
        FIELD(int, number, 8) = gap ? gap : 10;
        int x = (int)(uint32_t)at + (int)CALL(NumberFont_MeasureWidth, number, FIELD(int, self, 0x28), 1, 0) / 2;
        int y = (int)(at >> 32) - (int)CALL(NumberFont_GetHeight, number) / 2;
        CALL(NumberFont_DrawBouncing, number, dst, x, y, FIELD(int, self, 0x28), FIELD(int, self, 0x34) * 2, 1, 0);
    }
    offset = OFFSET(list, mine + 3);
    pic = CALL(ImageList_Get, list, mine + 3);
    DRAW_PART(dst, pic, offset / 1000, offset % 1000, 0, 0);

    PICTURE_SIZE(CALL(ImageList_Get, list, mine + 5), &w, &h);
    int life = FIELD(int, self, 0x24);
    if (life > 8000) life = 8000;
    struct rect part = { 0, 0, life * w / 8000, h };
    offset = OFFSET(list, mine + 5);
    i = mine + 5;
    pic = picture(list, &i);
    DRAW_PART(dst, pic, offset / 1000, offset % 1000, &part, 0);

    offset = OFFSET(list, 0);   /* theirs, and a million times mine */
    i = 0;
    pic = picture(list, &i);
    FIELD(int, number, 8) = 10;
    FIELD(uint32_t, number, 4) = pic;
    CALL(NumberFont_Draw, number, dst, offset / 1000000, (mine ? offset / 1000 : offset) % 1000, FIELD(int, self, 0x24), 0, 0);

    if (CALL(Duel_IsMatch)) {
        const uint8_t *digits = (const uint8_t *)ADDR(Match_DuelResults);
        uint8_t *table = FIELD(uint8_t *, self, 0x10) + 0x10c;
        int places = OFFSET(table, 0), rows = OFFSET(table, 1), n = digits[3];
        int x = places / 1000000, ys[2] = { places % 1000, places / 1000 % 1000 }, y = ys[mine];
        int row[4] = { 0, rows / 10000, rows / 100 % 100, rows % 100 };
        for (int k = 0; k < 3; k++) {
            int digit = 0;
            if (k < n) digit = k == n - 1 && !digits[k] ? (GAME_VAR(int, ADDR(Game_FrameCount)) >> 4 & 1) + 1 : mine + digits[k] * 2 + 1;
            table = FIELD(uint8_t *, self, 0x10) + 0x10c;
            i = digit;
            PICTURE_SIZE(picture(table, &i), &w, &h);
            table = FIELD(uint8_t *, self, 0x10) + 0x10c;
            part = (struct rect){ 0, row[k], w, row[k + 1] };
            i = digit;
            pic = picture(table, &i);
            DRAW_PICTURE(dst, pic, x, y + row[k], &part);
        }
    }
    offset = OFFSET(list, mine + 1);
    i = mine + 1;
    pic = picture(list, &i);
    return CALL_THIS(VIRTUAL(dst, 0x4c), dst, pic, offset / 1000, offset % 1000, 0, 0, 0);
}
