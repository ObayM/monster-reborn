/* Init */
#include "../types/image_list.h"
#include "../types/life_display.h"
#include "../pictures.h"

GAME_EMPTY_INIT(0x47c2c0, LifeDisplay_StaticInit)

static uint32_t load_le32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

/* constructor: initializes the display and lazily loads the shared number font pictures */
GAME_FN(0x47c310, THISCALL, LifeDisplay *, LifeDisplay_Construct, (LifeDisplay *self)) {
    uint8_t joined[16];
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *name_alloc = frame + 0x11;
    uint8_t *file_alloc = frame + 0x12;
    uint8_t *path_alloc = frame + 0x13;
    String *path = (String *)(frame + 0x1c);        /* gets "Mege/y/" */
    String *file_name = (String *)(frame + 0x2c);   /* gets "duel/font/number.txt" */

    CALL(ScreenObject_Construct, self, 1);
    self->pictures = 0;
    self->digits.vtbl = ADDR(NumberFont_Vtable);

    uint32_t users = NumberFont_Users++;
    if (users == 0) {
        Layout *pictures = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (pictures != NULL) {
            CALL(ImageList_ConstructBase, pictures);
            CALL(Vector_Construct, &pictures->list.images);

            pictures->list.vtbl = ADDR(ImageList_Vtable);
            pictures->list.has_load_options = 0;
            pictures->list.load_option_c = 0;
            pictures->list.load_option_b = 0;
            pictures->list.load_option_a = 0;

            CALL(Vector_ConstructWithAlloc, &pictures->name, name_alloc);
            pictures->list.vtbl = ADDR(Layout_Vtable);
        }
        NumberFont_Pictures = pictures;

        uint32_t file_str = CALL(String_Construct, file_name, STR(0x5eb7d4, "duel/font/number.txt"), file_alloc);
        uint32_t path_str = CALL(String_Construct, path, STR(0x5eb5e0, "Mege/y/"), path_alloc);
        CALL(String_Concat, joined, path_str, file_str);

        CALL_THIS(*(uint32_t *)pictures->list.vtbl, pictures,
                  load_le32(joined), load_le32(joined + 4), load_le32(joined + 8), load_le32(joined + 12));

        CALL(String_Tidy, path, 1);
        CALL(String_Tidy, file_name, 1);
    }

    self->digits.glyphs = NULL;
    self->digits.columns = 10;
    self->player = 0;
    self->life = 8000;
    self->change = 0;
    self->source = -1;
    self->hold = 0;
    self->time = 0x100;
    self->count_time = 0;
    self->blink = 0;
    self->base.vtbl = ADDR(LifeDisplay_Vtable);
    self->base.layer = 0x180;
    return self;
}

GAME_DELETE(0x47c490, LifeDisplay_Delete, LifeDisplay_Destruct)

/* busy while the count-off time is still running, unless nothing is pending */
GAME_FN(0x47c4b0, THISCALL, uint32_t, LifeDisplay_IsBusy, (LifeDisplay *display)) {
    if (display->time >= 0x100 && (display->hold != 0 || display->change == 0)) {
        return 0;
    }
    return 1;
}

/* life points can't go below zero */
GAME_FN(0x47c4d0, THISCALL, void, LifeDisplay_SetLife, (LifeDisplay *display, int32_t points)) {
    display->life = points < 0 ? 0 : points;
}

/* records a life point change to count off later; if a hold is still set, clears it instead */
GAME_FN(0x47c4f0, THISCALL, void, LifeDisplay_Change, (LifeDisplay *display, int32_t change, uint32_t source, uint32_t hold)) {
    if (display->hold != 0) {
        CALL(LifeDisplay_ClearHold, display);
        return;
    }
    display->source = source;
    display->time = 0;
    display->change = change;
    display->hold = (uint8_t)hold;
    CALL(Sound_Play, change >= 0 ? 0x1000001f : 0x10000009, 0);
}

GAME_FN(0x47c540, THISCALL, void, LifeDisplay_ClearHold, (LifeDisplay *display)) {
    display->hold = 0;
}

GAME_FN(0x47c550, THISCALL, uint32_t, LifeDisplay_CancelChange, (LifeDisplay *display)) {
    display->change = 0;
    display->hold = 0;
    return 0;
}

/* counts the pending change off by hundreds, tens and ones, moving the displayed life points along */
GAME_FN(0x47c560, THISCALL, void, LifeDisplay_Update, (LifeDisplay *display)) {
    int32_t change = display->change;
    int32_t negated = change < 0;
    int32_t amount;
    int32_t step;
    int32_t abs_change;
    int32_t life;
    int32_t blink;

    display->count_time = ((display->blink != 0) + display->count_time + 1) & 0x7f;

    amount = negated ? (int32_t)(0u - (uint32_t)change) : change;

    if (display->time < 0x100) {
        display->time = display->time + 8;
    } else if (display->hold == 0) {
        if (amount >= 100) {
            amount = amount - 100;
            step = negated ? -100 : 100;
            display->life = display->life + step;
            CALL(Player_ChangeLife, display->player, (uint32_t)step);
        } else if (amount >= 10) {
            amount = amount - 10;
            step = negated ? -10 : 10;
            display->life = display->life + step;
            CALL(Player_ChangeLife, display->player, (uint32_t)step);
        } else if (amount >= 1) {
            amount = amount - 1;
            step = negated ? -1 : 1;
            display->life = display->life + step;
            CALL(Player_ChangeLife, display->player, (uint32_t)step);
        }
    }

    change = display->change;
    abs_change = change < 0 ? (int32_t)(0u - (uint32_t)change) : change;
    if (amount != abs_change) {
        display->blink = 0x1f;
    }
    if (negated) {
        amount = (int32_t)(0u - (uint32_t)amount);
    }
    life = display->life;
    display->change = amount;
    if (life < 0) life = 0;
    display->life = life;
    if (life > 0xffff) life = 0xffff;
    display->life = life;

    blink = display->blink;
    display->blink = blink - (blink > 0);
}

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
