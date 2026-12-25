#include "../types/panel.h"
#include "../pictures.h"

/* Asks the layout's shared object which picture belongs to the panel's page, tells the
 * layout to show that one and returns the picture. scratch is a slot of the original
 * stack frame: the page goes in, the picture index comes back, and it is read again
 * after each call because those calls may change it. */
static void *SortPanel_SelectedPicture(SortPanel *self, uint32_t *scratch)
{
    *scratch = self->panel.page;
    void *shared = self->panel.pictures.list.ref.obj;
    VCALL(shared, 0x00, scratch);

    uint32_t index = *scratch;
    VCALL(&self->panel.pictures, 0x08, index, 0xffffffff);

    index = *scratch;
    FIELD(uint32_t *, self, 0x38)[index] = 0;

    return ((OwnedPtr *)self->panel.pictures.list.images.first)[index].ptr;
}

/* draws the page's picture while the panel moves, and the buttons once it is open */
GAME_FN(0x462a60, THISCALL, void, SortPanel_Draw, (SortPanel *self, void *target)) {
    if (self->panel.page == 2) {
        return;
    }

    uint8_t *frame = (uint8_t *)guest_frame();
    CALL(Panel_GetOpeningRect, self,
              (uint32_t)(frame + 0x18),
              (uint32_t)(frame + 0x28),
              (uint32_t)(frame + 0x20),
              (uint32_t)(frame + 0x14));

    void *picture = SortPanel_SelectedPicture(self, (uint32_t *)(frame + 0x10));
    VCALL(picture, 0x70, 0xbff00);

    int32_t state = self->panel.state;
    if (state == PANEL_OPENING || state == PANEL_SWITCHING || state == PANEL_CLOSING) {
        picture = SortPanel_SelectedPicture(self, (uint32_t *)(frame + 0x10));
        uint32_t x = self->panel.x + *(uint32_t *)(frame + 0x18);
        uint32_t y = self->panel.y + *(uint32_t *)(frame + 0x1c);

        VCALL(target, 0x10, picture, x, y, *(uint32_t *)(frame + 0x14),
              (uint32_t)(frame + 0x28), (uint32_t)(frame + 0x20), 0);
    } else if (state == PANEL_OPEN) {
        picture = SortPanel_SelectedPicture(self, (uint32_t *)(frame + 0x10));
        VCALL(target, 0x08, picture, self->panel.x, self->panel.y, 0, 0, 0);

        for (int32_t i = 0;
             i < GAME_VAR(int32_t, ADDR(SortPanel_ButtonCounts) + self->panel.page * 4);
             i++) {
            VCALL(&self->buttons[i], BUTTON_DRAW, target);
        }
    }
}
