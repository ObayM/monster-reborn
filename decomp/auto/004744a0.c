#include "../types/asset_list.h"
#include "../types/deck_windows.h"

/* has the page's background picture loaded, its number is left in *page */
static void LoadPagePicture(Layout *pictures, int32_t *page)
{
    VCALL(pictures->list.ref.obj, 0, page);
    VCALL(pictures, ASSETLIST_USE, *page, -1);
    ((int32_t *)((AssetList *)pictures)->age.data)[*page] = 0;
}

/* how many buttons the window has on its page */
static int32_t ButtonCount(NoticeWindow *self)
{
    return NoticeWindow_ButtonCounts[self->panel.page + self->kind * 4];
}

/* Draws the current page's picture, and the button once the window is open. */
GAME_FN(0x4744a0, THISCALL, void, NoticeWindow_Draw, (NoticeWindow *self, Surface *target)) {
    if (self->panel.page == 1)
        return;

    uint8_t *frame = (uint8_t *)guest_frame();
    Layout *pictures = &self->panel.pictures;
    int32_t *page = (int32_t *)(frame + 0x10);

    CALL(Panel_GetOpeningRect, self, frame + 0x18, frame + 0x28, frame + 0x20, frame + 0x14);

    switch (self->panel.state) {
    case PANEL_OPENING:
    case PANEL_SWITCHING:
    case PANEL_CLOSING: {
        *page = self->panel.page;
        LoadPagePicture(pictures, page);

        uint32_t offset_y = ORIG_STACK(uint32_t, 0x1c);
        uint32_t alpha = ORIG_STACK(uint32_t, 0x14);
        uint32_t y = self->panel.y + offset_y;
        uint32_t offset_x = ORIG_STACK(uint32_t, 0x18);
        uint32_t x = self->panel.x + offset_x;
        uint32_t number = ORIG_STACK(uint32_t, 0x10);
        uint32_t sprite = (uint32_t)((OwnedPtr *)pictures->list.images.first)[number].ptr;

        VCALL(target, 0x10, sprite, x, y, alpha, frame + 0x28, frame + 0x20, 0);
        return;
    }
    case PANEL_OPEN: {
        *page = self->panel.page;
        LoadPagePicture(pictures, page);

        int32_t y = self->panel.y;
        int32_t x = self->panel.x;
        uint32_t sprite = (uint32_t)((OwnedPtr *)pictures->list.images.first)[*page].ptr;
        VCALL(target, SURFACE_COPY_KEYED, sprite, x, y, 0, 0, 0);

        for (int32_t i = 0; i < ButtonCount(self); i++)
            VCALL(&self->ok + i, BUTTON_DRAW, target);
        return;
    }
    }
}
