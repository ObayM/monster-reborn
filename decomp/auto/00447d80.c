#include "../types/button.h"
#include "../pictures.h"

/* asks the picture list's shared object for the selected item, then sets pointed_at when (x, y) falls in the item's rectangle */
GAME_FN(0x447d80, THISCALL, uint32_t, Button_HitTest, (Button *self, int32_t x, int32_t y))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *item = (uint32_t *)(frame + 0x8);
    uint32_t *width = (uint32_t *)(frame + 0xc);
    uint32_t *height = (uint32_t *)(frame + 0x10);
    Layout *pictures = &self->pictures;

    *item = 0;
    void *provider = pictures->list.ref.obj;
    VCALL(provider, 0, item);
    VCALL(pictures, 8, *item, -1);
    FIELD(uint32_t *, &pictures->list, 0x28)[*item] = 0;
    OwnedPtr *entry = &((OwnedPtr *)pictures->list.images.first)[*item];
    PICTURE_SIZE((uint32_t)entry->ptr, width, height);

    int32_t edge = self->x;
    if (x > edge) {
        edge += *width;
        if (x < edge) {
            edge = self->y;
            if (y > edge) {
                edge += *height;
                if (y < edge) {
                    self->pointed_at = 1;
                    return ((uint32_t)edge & 0xffffff00u) | 1u;
                }
            }
        }
    }
    self->pointed_at = 0;
    return (uint32_t)edge & 0xffffff00u;
}
