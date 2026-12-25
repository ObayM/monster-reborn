#include "../pictures.h"

/* draws a card, however far it's turned over, with the pointer's shift while it's being dragged */
GAME_FN(0x46b510, THISCALL, void, CardTile_Draw, (uint8_t *self, uint32_t dst))
{
    int x = FIELD(int, self, 0x54), y = FIELD(int, self, 0x58), turn = FIELD(int, self, 0x74), i = 0, w, h;
    int angle, scale;
    uint32_t pic = turn > 0x7f ? CALL(ImageList_Get, PICTURES, FIELD(uint32_t, self, 0x14)) : picture((void *)(uintptr_t)PICTURES, &i);
    PICTURE_SIZE(pic, &w, &h);
    if (FIELD(uint32_t, self, 0x80) != 0x100) {
        turn = FIELD(int, self, 0x74);
        int size[2] = { (turn > 0x7f ? turn - 0x80 : 0x80 - turn) * w / 128, h };
        if (FIELD(uint32_t, self, 0x18) == 3) {
            int small[2] = { w * 7 / 10, h * 7 / 10 };
            CALL(Surface_BlitConvert, dst, pic, x - w / 2, y - h / 2, 0, small, 0);
            return;
        }
        angle = FIELD(int, self, 0x7c), scale = FIELD(int, self, 0x78);
        if (!angle && scale == 0x10000) CALL(Surface_BlitConvert, dst, pic, (w - size[0]) / 2 - w / 2 + x, y - h / 2, 0, size, 0);
        else CALL(Sprite_DrawRotatedScaled, dst, pic, x - (scale * w / 2 >> 16), y - (scale * h / 2 >> 16), angle, scale, 4, 0, 0);
        return;
    }
    if ((GAME_VAR(uint8_t *, ADDR(DeckTable_PointedTile)) == self || FIELD(uint32_t, self, 0x44)) && DeckTable_Dragging) {
        uint32_t mouse = (uint32_t)Mouse_Object;
        char pressed, released, unused[2];
        int mx, my;
        CALL_THIS(VIRTUAL(mouse, 0x14), mouse, &pressed, &unused[0]);
        CALL_THIS(VIRTUAL(mouse, 0x30), mouse, &released, &unused[1]);
        CALL_THIS(VIRTUAL(mouse, 4), mouse, &mx, &my);
        if (pressed) FIELD(int, self, 0x88) = x - mx, FIELD(int, self, 0x8c) = y - my;
        if (released) FIELD(int, self, 0x8c) = FIELD(int, self, 0x88) = 0;
        if (DeckTable_Dragging) x = FIELD(int, self, 0x88) + mx, y = FIELD(int, self, 0x8c) + my;
    }
    if (FIELD(uint32_t, self, 0x18) != 3) {
        angle = FIELD(int, self, 0x7c), scale = FIELD(int, self, 0x78);
        if (angle || scale != 0x10000) {
            CALL(Sprite_DrawRotatedScaled, dst, pic, x - (scale * w / 2 >> 16), y - (scale * h / 2 >> 16), angle, scale, 4, 0, 0);
            return;
        }
        CALL(Surface_BlitConvert, dst, pic, x - w / 2, y - h / 2, 0, 0, 0);
        if (FIELD(uint32_t, self, 0x44)) {
            CALL_THIS(VIRTUAL(dst, 0xac), dst, pic, x - w / 2, y - h / 2, 0x50, 0, 0, 0);
            CALL(CardTile_DrawCursor, self, dst, x, y, 0, 0);
            return;
        }
        if (GAME_VAR(uint8_t *, ADDR(DeckTable_PointedTile)) == self && DeckTable_ShowPointed) CALL_THIS(VIRTUAL(dst, 0xac), dst, pic, x - w / 2, y - h / 2, 0x50, 0, 0, 0);
        if (GAME_VAR(uint8_t *, ADDR(DeckTable_SelectedTile)) == self) CALL(CardTile_DrawCursor, self, dst, x, y, 0, 1);
        return;
    }
    int all_w, all_h;
    PICTURE_SIZE(pic, &all_w, &all_h);
    int small[2] = { all_w * 7 / 10, all_h * 7 / 10 };
    if (FIELD(uint32_t, self, 0x4c) && !self[0x1e]) {
        CALL(Surface_BlitConvert, dst, pic, x - w / 2, y - h / 2, 0, small, 0);
        if (GAME_VAR(uint8_t *, ADDR(DeckTable_PointedTile)) == self && DeckTable_ShowPointed) CALL_THIS(VIRTUAL(dst, 0xac), dst, pic, x - w / 2, y - h / 2, 0x50, 0, small, 0);
        if (GAME_VAR(uint8_t *, ADDR(DeckTable_SelectedTile)) == self) CALL(CardTile_DrawCursor, self, dst, x, y, 8, 1);
        return;
    }
    CALL_THIS(VIRTUAL(dst, 0x7c), dst, pic, x - w / 2, y - h / 2, 0x6e, 0, small, 0);
    if (FIELD(uint32_t, self, 0x44)) CALL(CardTile_DrawCursor, self, dst, x, y, 8, 1);
}
