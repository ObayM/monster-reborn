#include "../pictures.h"

/* draws the trunk panel: frame and column pictures, the scroll bar, then the copies and limit labels of each visible deck row */
GAME_FN(0x46ddb0, THISCALL, uint32_t, TrunkPanel_Draw, (uint8_t *self, uint32_t view))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t pictures = (uint32_t)(uintptr_t)(self + 0x11c);
    uint32_t *vtbl;
    uint32_t slide;
    uint32_t picture;

    slide = *(volatile uint32_t *)(uintptr_t)ADDR(TrunkPanel_SlideX);
    *(volatile uint32_t *)(frame + 0x18) = (uint32_t)(0xbd - slide);
    *(volatile uint32_t *)(frame + 0x10) = 0;
    *(volatile uint32_t *)(frame + 0x14) = 0;
    *(volatile uint32_t *)(frame + 0x1c) = 0x258;

    vtbl = *(uint32_t **)(uintptr_t)view;
    picture = CALL(ImageList_Get, (void *)(uintptr_t)pictures, 6);
    CALL_THIS(vtbl[3], (void *)(uintptr_t)view, picture, 0x247, 0, 0, 0, 0);

    vtbl = *(uint32_t **)(uintptr_t)view;
    picture = CALL(ImageList_Get, (void *)(uintptr_t)pictures, 7);
    CALL_THIS(vtbl[3], (void *)(uintptr_t)view, picture, 0x247, 0x255, 0, 0, 0);

    vtbl = *(uint32_t **)(uintptr_t)view;
    slide = *(volatile uint32_t *)(uintptr_t)ADDR(TrunkPanel_SlideX);
    CALL_THIS(vtbl[2], (void *)(uintptr_t)view,
              (uint32_t)(uintptr_t)(self + 0x1a8),
              slide + 0x2a8,
              0,
              (uint32_t)(uintptr_t)(frame + 0x10),
              0, 0);

    {
        int32_t open = (int32_t)(*(uint32_t *)(self + 0x104) - 0x80);
        uint32_t shown = (open > 0) ? (uint32_t)open : 0;
        int32_t cards_y = (int32_t)(shown * 0x27);
        cards_y = (cards_y + ((cards_y >> 31) & 0x7f)) >> 7;
        cards_y -= 0x27;
        vtbl = *(uint32_t **)(uintptr_t)view;
        picture = CALL(ImageList_Get, (void *)(uintptr_t)pictures, 2);
        CALL_THIS(vtbl[2], (void *)(uintptr_t)view, picture, 0x26c, (uint32_t)cards_y, 0, 0, 0);
    }

    *(volatile uint32_t *)(frame + 0x24) = 1;

    {
        uint32_t selector = *(uint32_t *)(self + 0x16c);
        uint32_t *selector_vtbl = *(uint32_t **)(uintptr_t)selector;
        CALL_THIS(selector_vtbl[0], (void *)(uintptr_t)selector, (uint32_t)(uintptr_t)(frame + 0x24));
    }
    {
        uint32_t row = *(volatile uint32_t *)(frame + 0x24);
        uint32_t *list_vtbl = *(uint32_t **)(uintptr_t)(self + 0x11c);
        CALL_THIS(list_vtbl[2], (void *)(uintptr_t)(self + 0x11c), row, 0xffffffff);
    }
    {
        uint32_t row = *(volatile uint32_t *)(frame + 0x24);
        uint32_t marks = *(uint32_t *)(self + 0x144);
        *(volatile uint32_t *)(uintptr_t)(marks + row * 4) = 0;
    }
    {
        uint32_t row = *(volatile uint32_t *)(frame + 0x24);
        uint32_t texts = *(uint32_t *)(self + 0x17c);
        uint32_t text = *(uint32_t *)(uintptr_t)(texts + row * 8 + 4);
        uint32_t *text_vtbl = *(uint32_t **)(uintptr_t)view;
        CALL_THIS(text_vtbl[2], (void *)(uintptr_t)view, text, 0x2ff, 0, 0, 0, 0);
    }
    {
        uint32_t *scroll_vtbl = *(uint32_t **)(uintptr_t)(self + 0x10);
        CALL_THIS(scroll_vtbl[5], (void *)(uintptr_t)(self + 0x10), view);
    }

    {
        uint32_t row = 0;
        uint32_t row_y = 0;
        uint32_t labels = (uint32_t)(uintptr_t)self + 0x3d8c;
        for (;;) {
            uint32_t table = *(uint32_t *)(self + 0x228);
            uint32_t first = *(uint32_t *)(uintptr_t)(table + 0xe4);
            int32_t rows;
            if (first != 0) {
                uint32_t size = (*(uint32_t *)(uintptr_t)(table + 0xe8) - first) & 0xfffffff0;
                if ((int32_t)size > 0xa0)
                    rows = 10;
                else
                    rows = (int32_t)(*(uint32_t *)(uintptr_t)(table + 0xe8) - first) >> 4;
            } else {
                rows = 0;
            }
            if ((int32_t)row >= rows)
                break;
            {
                uint32_t column_y = *(volatile uint32_t *)(uintptr_t)ADDR(DeckTable_OriginY);
                uint32_t column_x = *(volatile uint32_t *)(uintptr_t)ADDR(DeckTable_ListOriginX);
                uint32_t open_slide = *(volatile uint32_t *)(uintptr_t)ADDR(TrunkPanel_SlideX);
                uint32_t limit_y;
                uint32_t limit_x;
                row++;
                *(volatile uint32_t *)(uintptr_t)labels = row_y + column_y + 0x23;
                *(volatile uint32_t *)(uintptr_t)(labels - 4) = column_x + open_slide + 0xf;
                column_y = *(volatile uint32_t *)(uintptr_t)ADDR(DeckTable_OriginY);
                column_x = *(volatile uint32_t *)(uintptr_t)ADDR(DeckTable_ListOriginX);
                open_slide = *(volatile uint32_t *)(uintptr_t)ADDR(TrunkPanel_SlideX);
                limit_y = row_y + column_y - 2;
                row_y += 0x37;
                limit_x = column_x + open_slide - 1;
                *(volatile uint32_t *)(uintptr_t)(labels + 0x870) = limit_y;
                *(volatile uint32_t *)(uintptr_t)(labels + 0x86c) = limit_x;
                labels += 0xd8;
            }
        }
        return labels;
    }
}
