#include "../types/card_tile.h"
#include "../types/deck_table.h"
#include "../types/game_mouse.h"
#include "../pictures.h"

/* draws a card, however far it's turned over, with the pointer's shift while it's being dragged */
GAME_FN(0x46b510, THISCALL, void, CardTile_Draw, (CardTile *self, Surface *dst))
{
    int x = self->x, y = self->y, turn = self->turn, i = 0, w, h;
    int angle, scale;
    uint32_t pic = turn > 0x7f ? CALL(ImageList_Get, PICTURES, self->sprite.card) : picture((void *)(uintptr_t)PICTURES, &i);
    PICTURE_SIZE(pic, &w, &h);

    if (self->time != 0x100) {
        turn = self->turn;
        int size[2] = { (turn > 0x7f ? turn - 0x80 : 0x80 - turn) * w / 128, h };
        if (self->row == DECK_ROW_TRUNK) {
            int small[2] = { w * 7 / 10, h * 7 / 10 };
            CALL(Surface_BlitConvert, dst, pic, x - w / 2, y - h / 2, 0, small, 0);
            return;
        }
        angle = self->angle;
        scale = self->scale;
        if (!angle && scale == 0x10000)
            CALL(Surface_BlitConvert, dst, pic, (w - size[0]) / 2 - w / 2 + x, y - h / 2, 0, size, 0);
        else
            CALL(Sprite_DrawRotatedScaled, dst, pic, x - (scale * w / 2 >> 16), y - (scale * h / 2 >> 16), angle, scale, 4, 0, 0);
        return;
    }

    if ((DeckTable_PointedTile == self || self->picked) && DeckTable_Dragging) {
        GameMouse *mouse = Mouse_Object;
        char pressed, released, other[2];
        int mx, my;
        VCALL(mouse, 0x14, &pressed, &other[0]);
        VCALL(mouse, 0x30, &released, &other[1]);
        VCALL(mouse, 4, &mx, &my);
        if (pressed) { self->grab_x = x - mx; self->grab_y = y - my; }
        if (released) self->grab_y = self->grab_x = 0;
        if (DeckTable_Dragging) { x = self->grab_x + mx; y = self->grab_y + my; }
    }

    if (self->row != DECK_ROW_TRUNK) {
        angle = self->angle;
        scale = self->scale;
        if (angle || scale != 0x10000) {
            CALL(Sprite_DrawRotatedScaled, dst, pic, x - (scale * w / 2 >> 16), y - (scale * h / 2 >> 16), angle, scale, 4, 0, 0);
            return;
        }
        CALL(Surface_BlitConvert, dst, pic, x - w / 2, y - h / 2, 0, 0, 0);
        if (self->picked) {
            CALL_THIS(VIRTUAL(dst, 0xac), dst, pic, x - w / 2, y - h / 2, SURFACE_DRAW_ALIGNED, 0, 0, 0);
            CALL(CardTile_DrawCursor, self, dst, x, y, 0, 0);
            return;
        }
        if (DeckTable_PointedTile == self && DeckTable_ShowPointed)
            CALL_THIS(VIRTUAL(dst, 0xac), dst, pic, x - w / 2, y - h / 2, SURFACE_DRAW_ALIGNED, 0, 0, 0);
        if (GAME_VAR(uint32_t, ADDR(DeckTable_SelectedTile)) == (uint32_t)self)
            CALL(CardTile_DrawCursor, self, dst, x, y, 0, 1);
        return;
    }

    int all_w, all_h;
    PICTURE_SIZE(pic, &all_w, &all_h);
    int small[2] = { all_w * 7 / 10, all_h * 7 / 10 };
    if (self->copies && !self->unknown_1e) {
        CALL(Surface_BlitConvert, dst, pic, x - w / 2, y - h / 2, 0, small, 0);
        if (DeckTable_PointedTile == self && DeckTable_ShowPointed)
            CALL_THIS(VIRTUAL(dst, 0xac), dst, pic, x - w / 2, y - h / 2, SURFACE_DRAW_ALIGNED, 0, small, 0);
        if (GAME_VAR(uint32_t, ADDR(DeckTable_SelectedTile)) == (uint32_t)self)
            CALL(CardTile_DrawCursor, self, dst, x, y, 8, 1);
        return;
    }
    CALL_THIS(VIRTUAL(dst, 0x7c), dst, pic, x - w / 2, y - h / 2, 0x6e, 0, small, 0);
    if (self->picked)
        CALL(CardTile_DrawCursor, self, dst, x, y, 8, 1);
}
