#include "../types/help_tip.h"
#include "../pictures.h"
#include "../types/surface.h"

/* Exact arithmetic shift right by n bits. */
static int32_t sar_32_exact(int32_t v, uint32_t n) {
    uint32_t sh = n & 31u;
    uint32_t u = (uint32_t)v;
    if (v < 0) {
        return (int32_t)~((~u) >> sh);
    }
    return (int32_t)(u >> sh);
}

static int32_t div2_trunc(int32_t v) {
    uint32_t u = (uint32_t)v;
    uint32_t adjusted = u + (u >> 31);
    return sar_32_exact((int32_t)adjusted, 1);
}

/* Draws the picture for the shown help text over the duel, sliding in from the left while fading. */
GAME_FN(0x45e4a0, THISCALL, uint32_t, HelpTip_Draw, (HelpTip *self, Surface *target)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t shown = self->shown;
    if (shown < 0)
        return (uint32_t)shown;

    uint16_t spot = self->spot;
    uint64_t pos = CALL64(Place_GetScreenPos, (uint32_t)(spot & 1u),
                          (uint32_t)((spot >> 1) & 0x1fu), (uint32_t)((spot >> 6) & 0xffu));
    int32_t x = (int32_t)(uint32_t)pos;
    int32_t y = (int32_t)(uint32_t)(pos >> 32);

    /* place 11 (bits 1 to 5 of the spot, read again after the call) uses the full-sized card */
    int32_t card_height;
    if ((*(uint8_t *)&self->spot & 0x3e) == 0x16) {
        card_height = div2_trunc(CardArt_FullHeight);
    } else {
        card_height = CardArt_MiniHeight;
    }
    *(int32_t *)(frame + 0x14) = y;
    card_height = div2_trunc(card_height);
    *(int32_t *)(frame + 0x14) = (int32_t)((uint32_t)y - (uint32_t)card_height);

    int32_t fade = 0x100;
    if (self->time < 0x10) {
        uint32_t angle = ((uint32_t)self->time * 8u - 0x80u) & 0x1ffu;
        fade = sar_32_exact(Math_Cosines[angle], 8);
    }

    *(uint32_t *)(frame + 0x04) = (uint32_t)self->shown;
    void *art = self->pictures.list.ref.obj;
    uint32_t *art_vtbl = *(uint32_t **)art;
    CALL_THIS(art_vtbl[0], art, frame + 0x04);

    uint32_t index = *(uint32_t *)(frame + 0x04);
    uint32_t *list_vtbl = (uint32_t *)self->pictures.list.vtbl;
    CALL_THIS(list_vtbl[2], &self->pictures.list, index, 0xffffffffu);

    uint32_t *list_flags = (uint32_t *)FIELD(uint32_t, &self->pictures.list, 0x28);
    index = *(uint32_t *)(frame + 0x04);
    list_flags[index] = 0;

    uint8_t *images = self->pictures.list.images.first;
    index = *(uint32_t *)(frame + 0x04);
    Surface *picture = (Surface *)*(uint32_t *)(images + index * 8u + 4u);
    VCALL(picture, SURFACE_GET_SIZE, frame + 0x0c, frame + 0x08);

    int32_t limit = (int32_t)(800u - (uint32_t)div2_trunc(*(int32_t *)(frame + 0x0c)));
    if (x >= limit)
        x = limit;

    int32_t height = *(int32_t *)(frame + 0x08);
    int32_t top = *(int32_t *)(frame + 0x14);
    if (top <= height) {
        top = height;
        *(int32_t *)(frame + 0x14) = top;
    }

    uint32_t product = (uint32_t)height * (uint32_t)fade;
    uint32_t rounding = (product >> 31) ? 0xffu : 0u;
    *(int32_t *)(frame + 0x18) = *(int32_t *)(frame + 0x0c);
    *(int32_t *)(frame + 0x1c) = sar_32_exact((int32_t)(product + rounding), 8);

    *(uint32_t *)(frame + 0x04) = (uint32_t)self->shown;
    art = self->pictures.list.ref.obj;
    art_vtbl = *(uint32_t **)art;
    CALL_THIS(art_vtbl[0], art, frame + 0x04);

    index = *(uint32_t *)(frame + 0x04);
    list_vtbl = (uint32_t *)self->pictures.list.vtbl;
    CALL_THIS(list_vtbl[2], &self->pictures.list, index, 0xffffffffu);

    list_flags = (uint32_t *)FIELD(uint32_t, &self->pictures.list, 0x28);
    index = *(uint32_t *)(frame + 0x04);
    list_flags[index] = 0;

    images = self->pictures.list.images.first;
    index = *(uint32_t *)(frame + 0x04);
    picture = (Surface *)*(uint32_t *)(images + index * 8u + 4u);

    int32_t scaled_height = div2_trunc(*(int32_t *)(frame + 0x1c));
    int32_t height_half = div2_trunc(*(int32_t *)(frame + 0x08));
    int32_t draw_y = (int32_t)((uint32_t)*(int32_t *)(frame + 0x14)
                               - (uint32_t)height_half - (uint32_t)scaled_height);
    int32_t width_half = div2_trunc(*(int32_t *)(frame + 0x18));
    int32_t draw_x = (int32_t)((uint32_t)x - (uint32_t)width_half);

    index = *(uint32_t *)(frame + 0x04);
    images = self->pictures.list.images.first;
    picture = (Surface *)*(uint32_t *)(images + index * 8u + 4u);

    uint32_t *vtbl = (uint32_t *)target->vtbl;
    return CALL_THIS(vtbl[19], target, picture, draw_x, draw_y, 0u, frame + 0x18, 0u);
}
