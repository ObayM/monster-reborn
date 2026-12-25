#include "../types/card_info.h"
#include "../pictures.h"

#define READ32(a) (*(uint32_t *)(uint32_t)(a))
#define VTBL(o, off) READ32(READ32(o) + (off))

/* draws the scroll bar and the framed panel rows, and over them the attribute and type icons and the card text when a card is shown */
GAME_FN(0x41bb40, THISCALL, uint32_t, CardInfo_Draw, (CardInfo *self, Surface *surface)) {
    uint32_t scratch[8];
    uint32_t index;
    uint32_t result;
    uint8_t *text_sprite;
    ImageList *list;
    Surface *icon;
    void *source;
    void *layout;
    void *picture;
    TextLayoutRef *text_layout;
    uint32_t icon_index, value, icon_y, height, cell_width, kind;

    VCALL(self->scroll, CONTROL_DRAW, surface);

    kind = (uint16_t)self->shown_card;
    if (CALL(Card_IsMonster, kind) != 0) {
        text_sprite = self->text_sprite;
        VCALL(text_sprite, 0x38, (uint32_t)&scratch[1], (uint32_t)&scratch[3]);
        VCALL(self, CARDINFO_DRAW_FRAME_ROW, surface, self->bottom - self->unknown_1b8 - 1);
        value = (uint16_t)CALL(Language_Get);
        icon_y = (uint32_t)(value == 0) - self->unknown_1b8 + self->bottom;
        VCALL(surface, SURFACE_COPY_KEYED, text_sprite, self->right - scratch[1], icon_y, 0, 0, 0);

        kind = (uint16_t)self->shown_card;
        icon_index = CALL(Card_Attribute, kind) & 0xffff;
        list = &self->pictures.list;
        index = 0;
        VCALL(self->pictures.list.ref.obj, 0, &index);
        VCALL(list, 8, index, 0xffffffff);
        FIELD(uint32_t *, list, 0x28)[index] = 0;
        icon = (Surface *)((OwnedPtr *)list->images.first)[index].ptr;
        VCALL(icon, 0x38, (uint32_t)&scratch[0], (uint32_t)&scratch[2]);
        cell_width = (uint32_t)((int32_t)scratch[0] / *(int32_t *)(self->pictures.list.names + 4));
        scratch[5] = 0;
        scratch[4] = (icon_index - 1) * cell_width;
        scratch[0] = cell_width;
        scratch[6] = icon_index * cell_width;
        scratch[7] = scratch[2];
        index = 0;
        source = list->ref.obj;
        VCALL(source, 0, &index);
        VCALL(list, 8, index, 0xffffffff);
        FIELD(uint32_t *, list, 0x28)[index] = 0;
        icon = (Surface *)((OwnedPtr *)list->images.first)[index].ptr;
        VCALL(surface, 0x4c, icon, self->left - 1, self->bottom - self->unknown_1b8, (uint32_t)&scratch[4], 0, 0);

        kind = (uint16_t)self->shown_card;
        icon_index = CALL(Card_Type, kind) & 0xffff;
        index = 1;
        source = list->ref.obj;
        VCALL(source, 0, &index);
        VCALL(list, 8, index, 0xffffffff);
        FIELD(uint32_t *, list, 0x28)[index] = 0;
        icon = (Surface *)((OwnedPtr *)list->images.first)[index].ptr;
        VCALL(icon, 0x38, (uint32_t)&scratch[0], (uint32_t)&scratch[2]);
        cell_width = (uint32_t)((int32_t)scratch[0] / *(int32_t *)(self->pictures.list.names + 0xc));
        scratch[5] = 0;
        scratch[4] = (icon_index - 1) * cell_width;
        scratch[0] = cell_width;
        scratch[6] = icon_index * cell_width;
        scratch[7] = scratch[2];
        index = 1;
        source = list->ref.obj;
        VCALL(source, 0, &index);
        VCALL(list, 8, index, 0xffffffff);
        FIELD(uint32_t *, list, 0x28)[index] = 0;
        icon = (Surface *)((OwnedPtr *)list->images.first)[index].ptr;
        VCALL(surface, 0x4c, icon, self->left + 0xf, self->bottom - self->unknown_1b8, (uint32_t)&scratch[4], 0, 0);
    }

    result = self->shown_card;
    if (result != 0) {
        text_layout = &self->text_layout;
        layout = (void *)VCALL(text_layout, 8);
        VCALL(layout, 0x38, (uint32_t)&scratch[3], (uint32_t)&index);
        kind = (uint16_t)self->shown_card;
        height = self->bottom - self->top;
        if (CALL(Card_IsMonster, kind) != 0) {
            height += 0xffffffffu - self->unknown_1b8;
        }
        scratch[5] = self->top;
        scratch[4] = 0;
        scratch[6] = 0x320;
        scratch[7] = self->top + height;
        source = self->scroll;
        value = VCALL(source, 0x2c);
        picture = (void *)VCALL(text_layout, 8);
        result = VCALL(surface, 0x4c, picture, self->left, self->top - value, 0, 0, (uint32_t)&scratch[4]);
    }
    return result;
}
