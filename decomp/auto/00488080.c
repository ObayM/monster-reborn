#include "../types/popup.h"
#include "../types/surface.h"

/* the text's size, written into the original frame */
typedef struct TextSizeFrame {
    uint8_t unused[0xc];
    int32_t width;
    int32_t height;
} TextSizeFrame;

/* draws the dialog's laid out text centred in the window, a little below the middle */
GAME_FN(0x488080, THISCALL, uint32_t, Dialog_DrawText, (Dialog *self, Surface *target)) {
    TextSizeFrame *frame = (TextSizeFrame *)(uintptr_t)guest_frame();
    void *layout = (uint8_t *)self + 0x48;   /* text_style, which the header struct puts at 0x45 */
    uint32_t text = VCALL(layout, 8);
    VCALL(text, SURFACE_GET_SIZE, &frame->width, &frame->height);
    int32_t y = self->popup.y - self->popup.height / 2 + 6;
    int32_t x = self->popup.x - frame->width / 2;
    return VCALL(target, SURFACE_COPY_KEYED, text, x, y, 0, 0, 0);
}
