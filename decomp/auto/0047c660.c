#include "../types/image_list.h"
#include "../types/life_display.h"
#include "../pictures.h"

/* draws a player's life points: the number that's flying off it, the bar, the digits, and in a match the results so far */
GAME_FN(0x47c660, THISCALL, uint32_t, LifeDisplay_Draw, (LifeDisplay *self, uint32_t dst))
{
#define PICTURE_OFFSET(list, i) FIELD(int, FIELD(uint32_t, list, 8), (i) * 8 + 4)   /* 1000 times how far across, plus how far down */
    ImageList *list = (ImageList *)(self->pictures + 0x80);
    NumberFont *digits = &self->digits;
    int mine = self->player == (~Duel_Seats & 1);
    int i, w, h, offset;
    uint32_t pic;
    if (self->change) {
        int place = self->source;
        uint64_t at = CALL64(Place_GetScreenPos, self->player, place < 0 ? 5 : place, place < 0 ? 2 : 0);
        i = self->change > 0 ? 7 : 6;
        digits->glyphs = (Surface *)CALL(ImageList_Get, NumberFont_Pictures, i);
        int gap = PICTURE_OFFSET(NumberFont_Pictures, i);
        digits->columns = gap;
        digits->columns = gap ? gap : 10;
        int x = (int)(uint32_t)at + (int)CALL(NumberFont_MeasureWidth, digits, self->change, 1, 0) / 2;
        int y = (int)(at >> 32) - (int)CALL(NumberFont_GetHeight, digits) / 2;
        CALL(NumberFont_DrawBouncing, digits, dst, x, y, self->change, self->time * 2, 1, 0);
    }
    offset = PICTURE_OFFSET(list, mine + 3);
    pic = CALL(ImageList_Get, list, mine + 3);
    DRAW_PART(dst, pic, offset / 1000, offset % 1000, 0, 0);

    PICTURE_SIZE(CALL(ImageList_Get, list, mine + 5), &w, &h);
    int life = self->life;
    if (life > 8000) life = 8000;
    struct rect part = { 0, 0, life * w / 8000, h };
    offset = PICTURE_OFFSET(list, mine + 5);
    i = mine + 5;
    pic = picture(list, &i);
    DRAW_PART(dst, pic, offset / 1000, offset % 1000, &part, 0);

    offset = PICTURE_OFFSET(list, 0);   /* theirs, and a million times mine */
    i = 0;
    pic = picture(list, &i);
    digits->columns = 10;
    digits->glyphs = (Surface *)pic;
    CALL(NumberFont_Draw, digits, dst, offset / 1000000, (mine ? offset / 1000 : offset) % 1000, self->life, 0, 0);

    if (CALL(Duel_IsMatch)) {
        const uint8_t *results = Match_DuelResults;
        uint8_t *marks = (uint8_t *)self->pictures + 0x10c;
        int places = PICTURE_OFFSET(marks, 0), rows = PICTURE_OFFSET(marks, 1), played = results[3];
        int x = places / 1000000, ys[2] = { places % 1000, places / 1000 % 1000 }, y = ys[mine];
        int row[4] = { 0, rows / 10000, rows / 100 % 100, rows % 100 };
        for (int k = 0; k < 3; k++) {
            int digit = 0;
            if (k < played) digit = k == played - 1 && !results[k] ? (Game_FrameCount >> 4 & 1) + 1 : mine + results[k] * 2 + 1;
            marks = (uint8_t *)self->pictures + 0x10c;
            i = digit;
            PICTURE_SIZE(picture(marks, &i), &w, &h);
            marks = (uint8_t *)self->pictures + 0x10c;
            part = (struct rect){ 0, row[k], w, row[k + 1] };
            i = digit;
            pic = picture(marks, &i);
            DRAW_PICTURE(dst, pic, x, y + row[k], &part);
        }
    }
    offset = PICTURE_OFFSET(list, mine + 1);
    i = mine + 1;
    pic = picture(list, &i);
    return CALL_THIS(VIRTUAL(dst, 0x4c), dst, pic, offset / 1000, offset % 1000, 0, 0, 0);
}
