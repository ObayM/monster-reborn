#include "../types/dash_rect.h"
#include "../types/deck_table.h"

/* per-frame drag/hover handler: clamps the cursor, flags the tiles it overlaps, advances the state machine */
GAME_FN(0x46aa80, THISCALL, uint32_t, SelectBox_Update, (SelectBox *self)) {
    int32_t x = 0, y = 0;
    uint32_t copy[4];
    uint8_t key_held;

    key_held = (uint8_t)CALL(Keys_IsHeld, Keys_Object, 0x16);
    {
        uint32_t *mouse = (uint32_t *)Mouse_Object;
        CALL_THIS(((uint32_t *)*mouse)[1], mouse, &x, &y);  /* the mouse's current position */
    }

    if (((DashRect *)self->outline)->base.active != 0) {
        int32_t right_edge = TrunkPanel_SlideX + 0x2a7;
        int32_t left_edge = DeckTable_RowRects[0] - 0x2d;
        int32_t capped = (x < right_edge) ? x : right_edge;
        if (left_edge > capped) {
            x = left_edge;
        } else if (x >= right_edge) {
            x = right_edge;
        }
        if (y < 599) {
            if (y < 0) y = 0;
        } else {
            y = 599;
        }
        CALL(DashRect_SetRect, (DashRect *)self->outline, self->press_x, self->press_y, x, y, 9999);

        {
            uint32_t base = (uint32_t)DeckTable_Current;
            int32_t mode = FIELD(int32_t, base, 0xbdc);
            int32_t art_w = 0, art_h = 0;
            int32_t per_row;
            int32_t idx, column;
            int32_t half_w, half_h;
            uint32_t art, row_addr, first, last;
            uint32_t *vtbl;

            art = CALL(ImageList_Get, CardArt_MiniList, 0);
            vtbl = (uint32_t *)*(uint32_t *)art;
            CALL_THIS(vtbl[0x38 / 4], art, &art_w, &art_h);  /* the picture's size */
            idx = 0;
            half_w = art_w / 2;
            half_h = art_h / 2;

            if (mode == 0) {
                per_row = self->unknown_158;
            } else {
                uint32_t row = (uint32_t)(mode + 2) * 16 + base;
                uint32_t row_first = FIELD(uint32_t, row, 4);
                if (row_first == 0) per_row = 0;
                else per_row = ((int32_t)(FIELD(uint32_t, row, 8) - row_first)) >> 4;
            }
            row_addr = (uint32_t)(mode + 2) * 16 + base;
            CALL(Vector_ConstructTileCopy, copy, row_addr);

            first = copy[1];
            last = copy[2];
            column = 0;
            if (first != last) {
                uint32_t it = first + 4;
                do {
                    uint32_t tile = FIELD(uint32_t, it, 0);
                    int32_t px = FIELD(int32_t, tile, 0x54);
                    int32_t py = FIELD(int32_t, tile, 0x58);
                    int32_t cnt, dx;
                    int wraps = 0;

                    if (first == 0) cnt = 0;
                    else cnt = ((int32_t)(last - first)) >> 4;

                    if (idx == cnt - 1) {
                        wraps = 1;
                    } else if (mode != 3) {
                        column++;
                        if (column == per_row) wraps = 1;
                    }
                    if (wraps) {
                        column = 0;
                        dx = half_w * 2;
                    } else {
                        dx = FIELD(int32_t, FIELD(uint32_t, it, 0x10), 0x54) - px;
                    }

                    if (key_held == 0) {
                        FIELD(uint32_t, tile, 0x44) = 0;
                    }

                    if (px - half_w <= FIELD(int32_t, self, 0x140) &&
                        dx - half_w + px > FIELD(int32_t, self, 0x138) &&
                        py - half_h <= FIELD(int32_t, self, 0x144) &&
                        half_h + py > FIELD(int32_t, self, 0x13c) &&
                        FIELD(int32_t, DeckTable_Current, 0xbdc) == mode) {
                        FIELD(uint32_t, FIELD(uint32_t, it, 0), 0x44) = 1;
                    }
                    idx++;
                    it += 0x10;
                } while (it - 4 != last);
            }

            {
                uint32_t it = first;
                while (it != last) {
                    CALL_THIS(*(uint32_t *)*(uint32_t *)it, it, 0);  /* let go of the copy's references */
                    it += 0x10;
                }
            }
            CALL(Mem_Free, copy[1]);
        }
    }

    {
        uint32_t state = FIELD(uint32_t, self, 0);
        if (state == 1) {
            int32_t left_edge = DeckTable_RowRects[0] - 0x2d;
            if (x > left_edge && x < TrunkPanel_SlideX + 0x2a7) {
                ((DashRect *)self->outline)->base.active = 1;
                self->press_y = y;
                self->press_x = x;
                CALL(DashRect_SetRect, (DashRect *)self->outline, x, y, x, y, 9999);
                self->state = 2;
                DeckTable_Current->unknown_1bc = 1;
                return 0;
            }
            self->state = 0;
        } else if (state == 3) {
            uint32_t picked;
            ((DashRect *)self->outline)->base.active = 0;
            picked = CALL(DeckTable_CountPicked, DeckTable_Current);
            self->state = (picked != 0) ? 4 : 0;
            DeckTable_Current->unknown_1bc = 10;
            return 0;
        }
    }
    return 0;
}
