#include "../types/card_view.h"
#include "../types/duel_list.h"
#include "../types/number_font.h"
#include "../pictures.h"

/* draws the window with up to five cards, each with its marks, attack and defence; while it opens, just its scaled background */
GAME_FN(0x43b280, THISCALL, void, DuelList_Draw, (DuelList *self, Surface *dst))
{
    int i = self->scroll.shown, fade = self->popup.fade;
    if (fade) {
        uint32_t kind = self->kind;
        uint64_t at = CALL64(Place_GetScreenPos, self->player, kind >= LIST_FUSION && kind <= LIST_BANISHED ? kind + 0xb : -1u, 0);
        int px = (int)at, py = (int)(at >> 32);
        fade = self->popup.fade;
        int scale = EASE((fade > 0 ? 0x100 - fade : fade + 0x100) / 2 - 0x80) >> 8;
        int x = (self->popup.x - px) * scale / 256 + px, y = (self->popup.y - py) * scale / 256 + py;
        int size[2] = { self->popup.width * scale / 256, self->popup.height * scale / 256 };
        uint32_t pic = picture(&self->pictures, &i);
        DRAW_FADED(dst, pic, x - size[0] / 2, y - size[1] / 2, scale, 0, size);
        return;
    }
    int x = self->popup.x - self->popup.width / 2, y = self->popup.y - self->popup.height / 2;
    uint32_t pic = picture(&self->pictures, &i);
    CALL_THIS(VIRTUAL(dst, 0x4c), dst, pic, x, y, 0, 0, 0);
    ScrollBar *scroll = &self->scroll;
    CALL_THIS(VIRTUAL(scroll, CONTROL_SET_ORIGIN), scroll, self->popup.x, self->popup.y);
    CALL_THIS(VIRTUAL(scroll, CONTROL_DRAW), scroll, dst);
    uint32_t first_card = CALL_THIS(VIRTUAL(scroll, CONTROL_HIT_TEST), scroll);

    NumberFont text;
    char unused[4];
    text.vtbl = ADDR(NumberFont_Vtable);
    if (!NumberFont_Users++) {
        Layout *font = (Layout *)CALL(Mem_Alloc, 0x8c);
        if (font) {
            CALL(ImageList_Construct, font);
            CALL(Vector_ConstructWithAlloc, &font->name, &unused[0]);
            font->list.vtbl = ADDR(Layout_Vtable);
        }
        NumberFont_Pictures = font;
        CALL(ImageList_LoadGameFile, font, STR(0x5eb7d4, "duel/font/number.txt"));
    }
    text.glyphs = NULL;
    text.columns = 10;
    Layout *marks = &self->mark_pictures;
    for (int n = 0; n < 5; n++) {
        uint32_t *slot = (uint32_t *)&self->slots[n].obj, card = first_card + n;
        if (!*slot) continue;
        int room[2], w, h, *spot = (int *)CALL(DuelList_GetSlotPos, self, room, n), at[2] = { spot[0], spot[1] };
        uint32_t id = CALL(DuelList_GetCard, self, card);
        int flags = CALL(DuelList_GetMark, self, card);
        int mark = self->kind == 0x29 || flags & 0x800 ? 1 : 0;
        pic = picture(marks, &mark);
        PICTURE_SIZE(pic, &w, &h);
        DRAW_PICTURE(dst, pic, at[0] - w / 2, -(h / 2) - CardArt_MiniHeight / 2 + at[1] - 8, 0);
        mark = 2;
        pic = picture(marks, &mark);
        PICTURE_SIZE(pic, &w, &h);
        flags &= ~0x800;
        x = at[0] - (int)CALL(Bits_Count, flags) * w / 2;
        for (int k = 2; flags; k++, flags >>= 1) {
            if (!(flags & 1)) continue;
            int tall = CardArt_MiniHeight;
            mark = k;
            pic = picture(marks, &mark);
            DRAW_PICTURE(dst, pic, x, -(h / 2) - tall / 2 + at[1] - 8, 0);
            x += w;
        }
        /* the byte above the spot the call returns is its face-up bit */
        if (FIELD(uint8_t, CALL(CardView_GetSpot, *slot, &unused[2]), 1) & 0x80 && CALL(Card_IsMonster, id)) {
            text.glyphs = (Surface *)CALL(ImageList_Get, NumberFont_Pictures, 0);
            int width = *(int *)(NumberFont_Pictures->list.names + 4);
            text.columns = width ? width : 10;
            y = CardArt_MiniHeight / 2 + at[1] + 4;
            CALL(NumberFont_DrawDigit, &text, dst, at[0] + 3, y, 10, 0);
            guest_shift(-8);
            uint32_t stat = CALL(Card_Attack, id) & 0xffff;
            guest_shift(8);
            CALL(NumberFont_Draw, &text, dst, at[0] - 3, y, stat, 0, 0);
            guest_shift(-8);
            stat = CALL(Card_Defense, id) & 0xffff;
            guest_shift(8);
            CALL(NumberFont_Draw, &text, dst, at[0] + 0x1b, y, stat, 0, 0);
        }
        CALL_THIS(VIRTUAL(*slot, CARDVIEW_SET_CARD), *slot, id);
        ((CardView *)*slot)->spot.word = (((CardView *)*slot)->spot.word & ~0x3fc0) | (card << 6 & 0x3fc0);
        ((CardView *)*slot)->visible = 1;
        CALL_THIS(VIRTUAL(*slot, CARDVIEW_DRAW), *slot, dst);
        ((CardView *)*slot)->visible = 0;
        if ((int)CALL(DuelList_GetCount, self) <= 1) continue;
        int kind = self->kind;
        if (kind <= 6 || kind >= 0x28 || !CALL(Selection_GetNumber, card)) continue;
        mark = 7;
        text.glyphs = (Surface *)picture(NumberFont_Pictures, &mark);
        int width = *(int *)(NumberFont_Pictures->list.names + 0x3c);
        text.columns = width ? width : 10;
        guest_shift(-8);
        uint32_t order = CALL(Selection_GetNumber, card);
        guest_shift(8);
        CALL(NumberFont_DrawCentered, &text, dst, at[0], at[1], order, 0, 0);
    }
    text.vtbl = ADDR(NumberFont_Vtable);
    if (!--NumberFont_Users) {
        Layout *font = NumberFont_Pictures;
        if (font) {
            CALL_THIS(VIRTUAL(font, IMAGELIST_DELETE), font, 1);
            NumberFont_Pictures = NULL;
        }
    }
}
