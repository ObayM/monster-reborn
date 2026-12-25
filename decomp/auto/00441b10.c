#include "../types/dialogs.h"
#include "../pictures.h"
#include "../types/surface.h"

typedef struct RitualFrame {
    uint8_t unused[0x10];
    uint32_t icon;
    int32_t offset;
    int32_t row_width;
    int32_t step;
    int32_t icon_width;
    int32_t icon_height;
    int32_t icon_y;
    int32_t row_height;
} RitualFrame;

/* draws a row of icons under the text, one per level of the ritual, the ones still missing with the other picture */
GAME_FN(0x441b10, THISCALL, void, RitualDialog_Draw, (void *self, uint32_t target))
{
    /* the icon number and the sizes come back through the guest frame */
    RitualFrame *f = (RitualFrame *)guest_frame();
    RitualDialog *dialog = (RitualDialog *)self;

    CALL(Dialog_Draw, self, target);
    if (dialog->dialog.popup.fade != 0) {
        return;
    }

    uint32_t shared = FIELD(uint32_t, self, 0x138);
    f->icon = 0;
    VCALL(shared, 0x00, &f->icon);
    VCALL((uint8_t *)self + 0xe8, 0x08, f->icon, 0xffffffff);
    FIELD(uint32_t *, self, 0x110)[f->icon] = 0;
    uint32_t picture = FIELD(uint32_t, FIELD(uint32_t, self, 0x148), f->icon * 8 + 4);
    VCALL(picture, SURFACE_GET_SIZE, &f->icon_width, &f->icon_height);

    uint32_t text = VCALL((uint8_t *)self + 0x48, 0x08);
    VCALL(text, SURFACE_GET_SIZE, &f->row_width, &f->row_height);

    /* the icons move closer together when they don't fit */
    int32_t row = f->row_width;
    int32_t width = f->icon_width;
    int32_t count = dialog->level_count;
    int32_t room = row - width;
    int32_t step = width + 2;
    f->step = step;
    if (room < count * step) {
        f->step = room / count;
    }
    if (count <= 0) {
        return;
    }

    f->offset = 0;
    int32_t i = 0;
    do {
        int32_t x = dialog->dialog.popup.x - f->row_width / 2 + f->offset;
        int32_t half_height = dialog->dialog.popup.height / 2;
        int32_t half_icon = f->icon_height / 2;
        f->icon_y = (uint32_t)half_height - (uint32_t)half_icon + FIELD(uint32_t, self, 0x20) - 25u;

        uint32_t levels_left = CALL(Ritual_LevelsLeft);
        uint32_t lit = i >= (int32_t)(dialog->level_count - levels_left);
        uint32_t source = FIELD(uint32_t, self, 0x138);
        f->icon = lit;
        VCALL(source, 0x00, &f->icon);
        VCALL((uint8_t *)self + 0xe8, 0x08, f->icon, 0xffffffff);
        FIELD(uint32_t *, self, 0x110)[f->icon] = 0;

        VCALL(target, 0x08, FIELD(uint32_t, FIELD(uint32_t, self, 0x148), f->icon * 8 + 4), x, f->icon_y, 0, 0, 0);
        int32_t next = f->offset + f->step;
        count = dialog->level_count;
        i++;
        f->offset = next;
    } while (i < count);
}
