#include "../types/game.h"
#include "../types/image_list.h"

/* the effect, as far as drawing it goes */
typedef struct DuelStartEffect {
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint8_t unknown_05[0x0b];
    int32_t time;               /* 0x10 */
    Layout pictures;            /* 0x14 */
} DuelStartEffect;

/* value / 256 and value / 2, rounded toward zero */
static int32_t Div256(int32_t value) {
    return (int32_t)((uint32_t)value + ((uint32_t)(value >> 31) & 0xffu)) >> 8;
}

static int32_t Div2(int32_t value) {
    return (int32_t)((uint32_t)value - (uint32_t)(value >> 31)) >> 1;
}

/* draws the whole screen layer under the effect's picture, which closes in on the middle and leaves */
GAME_FN(0x451980, THISCALL, void, DuelStartEffect_Draw, (DuelStartEffect *self, uint32_t dst))
{
    /* slots of the original's own frame that keep values across the calls below */
    uint8_t *frame = (uint8_t *)guest_frame();
    DuelStartEffect **kept = (DuelStartEffect **)(frame + 0x18);
    int32_t *number = (int32_t *)(frame + 0x28);
    int32_t *width = (int32_t *)(frame + 0x10);
    int32_t *height = (int32_t *)(frame + 0x14);
    int32_t *size = (int32_t *)(frame + 0x1c);

    /* the third layer, made the size of the screen when first asked for */
    Game *game = Game_Instance;
    SharedRef *layer = &game->stage.layers[2];
    void *old_surface = layer->obj;
    *kept = self;
    if (old_surface == NULL) {
        uint32_t made = CALL(Surface_MakeNew);
        VCALL(layer, 4);
        if (made) {
            layer->obj = (void *)made;
            layer->prev = layer;
            layer->next = layer;
        }
        VCALL(layer->obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
        ((Surface *)layer->obj)->keep_pixels = 1;
    }
    {
        void *surface = layer->obj;
        VCALL(dst, SURFACE_DRAW, surface, 0, 0, 0, 0, 0);
    }

    int32_t time = self->time;
    int32_t scale;
    int32_t alpha;

    if (time < 0x40) {
        uint32_t index = ((uint32_t)time * 2u) & 0x1ffu;
        int32_t cosine = (int32_t)GAME_VAR(uint32_t, ADDR(Math_Cosines) + index * 4u);
        int32_t quarter = Div256(cosine);
        quarter = Div2(quarter);
        scale = (int32_t)((uint32_t)quarter + 0x100u);
    } else {
        scale = 0x100;
    }

    if (time < 0x40) {
        uint32_t index = ((uint32_t)time * 2u - 0x80u) & 0x1ffu;
        alpha = (int32_t)GAME_VAR(uint32_t, ADDR(Math_Cosines) + index * 4u) >> 8;
    } else if (time <= 0x100) {
        alpha = 0x100;
    } else {
        uint32_t index = ((uint32_t)time * 2u) & 0x1ffu;
        alpha = (int32_t)GAME_VAR(uint32_t, ADDR(Math_Cosines) + index * 4u) >> 8;
    }

    Layout *pictures = &self->pictures;

    {
        void *picker = self->pictures.list.ref.obj;
        *number = 0;
        VCALL(picker, 0, number);
    }

    int32_t index = *number;
    VCALL(pictures, 8, index, 0xffffffffu);
    FIELD(int32_t *, pictures, 0x28)[index] = 0;

    uint32_t image = (uint32_t)((OwnedPtr *)pictures->list.images.first)[index].ptr;
    VCALL(image, SURFACE_GET_SIZE, width, height);

    void *picker = self->pictures.list.ref.obj;
    int32_t scaled_width = Div256((int32_t)((uint32_t)*width * (uint32_t)scale));
    *number = 0;
    size[0] = scaled_width;
    int32_t scaled_height = Div256((int32_t)((uint32_t)*height * (uint32_t)scale));
    size[1] = scaled_height;

    VCALL(picker, 0, number);
    index = *number;
    VCALL(pictures, 8, index, 0xffffffffu);
    FIELD(int32_t *, pictures, 0x28)[index] = 0;

    int32_t across = size[0];
    int32_t down = size[1];
    uint32_t x = 400u - (uint32_t)Div2(across);
    uint32_t y = 300u - (uint32_t)Div2(down);

    index = *number;
    uint32_t shown = (uint32_t)((OwnedPtr *)pictures->list.images.first)[index].ptr;

    VCALL(dst, SURFACE_DRAW_FADED, shown, x, y, alpha, 0, size, 0);

    DuelStartEffect *effect = *kept;
    if (effect->time >= 0x140) {
        effect->active = 0;
        uint32_t transition = DuelTransition_Instance;
        if (transition) FIELD(uint8_t, transition, 5) = 0;
    }
}
