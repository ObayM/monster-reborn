#include "../types/panel.h"
#include "../pictures.h"

/* the slots of the original stack frame that Draw and its callees pass around */
typedef struct SortPanelDrawFrame {
    uint32_t scratch;   /* 0x10  the page goes in, the picture index comes back */
    int32_t alpha;      /* 0x14 */
    int32_t offset_x;   /* 0x18 */
    int32_t offset_y;   /* 0x1c */
    int32_t size;       /* 0x20 */
    int32_t spare_24;
    int32_t rect;       /* 0x28 */
} SortPanelDrawFrame;

/* Asks the layout's shared object which picture belongs to the panel's page, tells the
 * layout to show that one and returns the picture. scratch is a slot of the original
 * stack frame, so it is read again after each call because those calls may change it. */
static void *SortPanel_SelectedPicture(SortPanel *self, uint32_t *scratch)
{
    *scratch = self->panel.page;
    void *shared = self->panel.pictures.list.ref.obj;
    VCALL(shared, 0x00, scratch);

    uint32_t index = *scratch;
    VCALL(&self->panel.pictures, 0x08, index, 0xffffffff);

    index = *scratch;
    FIELD(uint32_t *, self, 0x38)[index] = 0;

    OwnedPtr *images = (OwnedPtr *)self->panel.pictures.list.images.first;
    return images[index].ptr;
}

/* draws the page's picture while the panel moves, and the buttons once it is open */
GAME_FN(0x462a60, THISCALL, void, SortPanel_Draw, (SortPanel *self, void *target)) {
    if (self->panel.page == 2) {
        return;
    }

    SortPanelDrawFrame *frame = (SortPanelDrawFrame *)(guest_frame() + 0x10);
    CALL(Panel_GetOpeningRect, self, &frame->offset_x, &frame->rect, &frame->size, &frame->alpha);

    void *picture = SortPanel_SelectedPicture(self, &frame->scratch);
    VCALL(picture, 0x70, 0xbff00);

    int32_t state = self->panel.state;
    if (state == PANEL_OPENING || state == PANEL_SWITCHING || state == PANEL_CLOSING) {
        picture = SortPanel_SelectedPicture(self, &frame->scratch);
        int32_t x = self->panel.x + frame->offset_x;
        int32_t y = self->panel.y + frame->offset_y;

        VCALL(target, 0x10, picture, x, y, frame->alpha, &frame->rect, &frame->size, 0);
    } else if (state == PANEL_OPEN) {
        picture = SortPanel_SelectedPicture(self, &frame->scratch);
        VCALL(target, 0x08, picture, self->panel.x, self->panel.y, 0, 0, 0);

        for (int32_t i = 0; i < SortPanel_ButtonCounts[self->panel.page]; i++) {
            VCALL(&self->buttons[i], BUTTON_DRAW, target);
        }
    }
}
