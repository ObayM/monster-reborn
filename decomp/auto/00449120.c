#include "../types/field_view.h"
#include "../pictures.h"
#include "../types/surface.h"

/* the scratch slots of the original's frame */
typedef struct FadeStack {
    uint8_t unused[0x10];
    int32_t number;             /* 0x10  of the picture */
    int32_t height;             /* 0x14 */
    int32_t width;              /* 0x18 */
    int32_t size[2];            /* 0x1c  the size it is drawn with */
} FadeStack;

/* arithmetic shift right, the sign bits put back by hand */
static int32_t ShiftRight(int32_t value, unsigned count) {
    uint32_t bits = (uint32_t)value >> count;
    if (value < 0) bits |= 0xffffffffu << (32u - count);
    return (int32_t)bits;
}

/* has the list load the picture its picker chooses for this number, then marks it as just used */
#define LOAD_PICTURE(layout, picker, number, id) \
    VCALL(picker, 0, &(number)); \
    id = (number); \
    VCALL(layout, 8, id, 0xffffffff); \
    FIELD(int32_t *, layout, 0x28)[id = (number)] = 0
#define PICTURE(layout, number) ((uint32_t)((OwnedPtr *)(layout)->list.images.first)[number].ptr)

/* draws the new terrain picture flashing up over the old one in the last part of the fade */
GAME_FN(0x449120, THISCALL, void, TerrainFade_Draw, (TerrainFade *self, uint8_t *renderer)) {
    FadeStack *stack = (FadeStack *)guest_frame();
    int32_t time = self->time;

    if (time < 0x40 || time < 0x180 || time >= 0x280) return;
    if (self->terrain == 0) {
        self->time = 0x280;
        return;
    }

    time -= 0x180;
    if (time >= 0x40) {
        if (time <= 0xc0) time = 0x40;
        else time -= 0x80;
    }

    Layout *list = (Layout *)self->pictures;
    stack->number = self->terrain * 2 + 1;
    void *picker = list->list.ref.obj;
    int32_t id;
    LOAD_PICTURE(list, picker, stack->number, id);
    VCALL(PICTURE(list, id), SURFACE_GET_SIZE, &stack->width, &stack->height);

    int32_t center_x = GAME_VAR(int32_t, 0x5db570);
    uint32_t angle = (uint32_t)time * 2u;
    uint32_t swell = angle & 0x1ffu;
    uint32_t fading = (angle - 0x80u) & 0x1ffu;
    int32_t stretch = ShiftRight((int32_t)((0u - (uint32_t)EASE(swell)) << 6), 16);
    stack->size[0] = (int32_t)((uint32_t)(stretch + 0x80) * (uint32_t)stack->width) / 128;

    int32_t cosine = EASE(fading);
    uint32_t product = (uint32_t)cosine * (uint32_t)stack->height;
    int32_t alpha = ShiftRight(cosine, 8);
    stack->size[1] = ShiftRight((int32_t)product, 16);

    if (alpha >= 0x100) {
        Layout *shown = (Layout *)self->pictures;
        void *chooser = shown->list.ref.obj;
        stack->number = self->terrain * 2 + 1;
        LOAD_PICTURE(shown, chooser, stack->number, id);
        int32_t y = 300 - stack->height / 2;
        int32_t x = center_x - stack->width / 2;
        uint32_t image = PICTURE(shown, stack->number);
        VCALL(renderer, 0x4c, image, x, y, 0, 0, 0);
        return;
    }
    if (alpha == 0) return;

    Layout *shown = (Layout *)self->pictures;
    void *chooser = shown->list.ref.obj;
    stack->number = self->terrain * 2 + 1;
    LOAD_PICTURE(shown, chooser, stack->number, id);
    OwnedPtr *images = (OwnedPtr *)shown->list.images.first;
    int32_t y = 300 - stack->size[1] / 2;
    int32_t x = center_x - stack->size[0] / 2;
    uint32_t image = (uint32_t)images[stack->number].ptr;
    VCALL(renderer, 0x18, image, x, y, alpha, 0, stack->size, 0);
}
