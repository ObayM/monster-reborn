#include "../types/panel.h"
#include "../pictures.h"
#include "../types/surface.h"

static uint32_t Panel_Word(uint32_t addr) {
    return FIELD(uint32_t, addr, 0);
}

/* moves the pointer to the button before the pointed one, wrapping to the last. With none pointed at, to the first */
GAME_FN(0x461780, THISCALL, void, Panel_PointAtPrevButton, (Panel *self)) {
    uint32_t index, width, height;

    uint32_t start = (uint32_t)self->buttons.first;
    if (!start) {
        return;
    }
    uint32_t end = (uint32_t)self->buttons.last;
    if (!((end - start) & 0xfffffff0u)) {
        return;
    }

    uint32_t cur = start;
    if (cur != end) {
        for (;;) {
            uint32_t pointed = Panel_Word(Panel_Word(cur + 4));
            if (((Button *)pointed)->pointed_at) {
                if (cur == start) {
                    Button *button = (Button *)Panel_Word(Panel_Word(end - 0xc));
                    uint32_t picture = CALL(ImageList_Get, &button->pictures, 0);
                    VCALL(picture, SURFACE_GET_SIZE, &width, &index);
                    uint32_t x = button->x + (int32_t)width / 2;
                    uint32_t y = button->y + (int32_t)index / 2;
                    CALL(PointerGlide_Start, Pointer_Object, x, y);
                    return;
                } else {
                    Button *button = (Button *)Panel_Word(Panel_Word(cur - 0xc));
                    uint32_t picture = CALL(ImageList_Get, &button->pictures, 0);
                    VCALL(picture, SURFACE_GET_SIZE, &index, &width);
                    uint32_t x = button->x + (int32_t)index / 2;
                    uint32_t y = button->y + (int32_t)width / 2;
                    CALL(PointerGlide_Start, Pointer_Object, x, y);
                    return;
                }
            }
            cur += sizeof(SharedRef);
            if (cur == end) {
                break;
            }
        }
    }

    uint32_t holder = Panel_Word(start + 4);
    index = 0;
    Button *button = (Button *)Panel_Word(holder);
    void *shared = button->pictures.list.ref.obj;
    VCALL(shared, 0x00, &index);
    VCALL(&button->pictures, 0x08, index, 0xffffffff);
    FIELD(uint32_t *, &button->pictures, 0x28)[index] = 0;
    void *picture = ((OwnedPtr *)button->pictures.list.images.first)[index].ptr;
    VCALL(picture, SURFACE_GET_SIZE, &width, &height);
    uint32_t x = button->x + (int32_t)width / 2;
    uint32_t y = button->y + (int32_t)height / 2;
    CALL(PointerGlide_Start, Pointer_Object, x, y);
}
