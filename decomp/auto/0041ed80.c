#include "../types/asset_list.h"
#include "../types/card_view.h"

/* Sizes the picture from the card list while it has no pixels yet, and redraws it when marked dirty */
GAME_FN(0x41ed80, THISCALL, uint32_t, CardPicture_Prepare, (CardPicture *self)) {
    uint32_t height, card, width;
    if (self->surface.format == 0) {
        ImageList *list = self->list;
        card = self->card;
        VCALL(list->ref.obj, 0, &card);
        VCALL(list, ASSETLIST_USE, card, 0xffffffff);
        ((int32_t *)((AssetList *)list)->age.data)[card] = 0;
        {
            void *source = ((OwnedPtr *)list->images.first)[card].ptr;
            VCALL(source, SURFACE_GET_SIZE, &width, &height);
        }
        if (self->scale != 0) {
            width = WIN32(MulDiv, width, self->scale, 0x10000);
            height = WIN32(MulDiv, height, self->scale, 0x10000);
        }
        uint32_t scaled_height = height;
        /* lying sideways unless the angle is a multiple of half a turn */
        if (self->angle % 180 == 0)
            VCALL(self, SURFACE_CREATE_CLEARED, width, scaled_height, 0);
        else
            VCALL(self, SURFACE_CREATE_CLEARED, scaled_height, width, 0);
    }
    if (self->dirty != 0) {
        ImageList *list = self->list;
        uint32_t card = self->card;
        self->dirty = 0;
        VCALL(list->ref.obj, 0, &card);
        VCALL(list, ASSETLIST_USE, card, 0xffffffff);
        ((int32_t *)((AssetList *)list)->age.data)[card] = 0;
        void *source = ((OwnedPtr *)list->images.first)[card].ptr;
        CALL(Sprite_DrawRotated, self, source, 0, 0, self->angle, self->scale);
    }
    return (uint32_t)self;
}
