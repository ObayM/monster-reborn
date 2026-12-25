#include "../types/card_view.h"
#include "../pictures.h"

/* makes the turned picture the slot holds, if there is none yet */
static void FieldPicture_Create(CardArt *self, SharedRef *slot, int32_t angle) {
    if (slot->obj == NULL) {
        CardPicture *picture = (CardPicture *)CALL(Mem_Alloc, sizeof(CardPicture));
        if (picture != NULL) {
            uint32_t card = FIELD(uint32_t, self, 4);
            ImageList *list = &CardArt_MiniList->list;
            CALL(Surface_Construct, &picture->surface);
            picture->angle = angle;
            picture->scale = 0;
            picture->dirty = 1;
            picture->list = list;
            picture->card = card;
            picture->surface.vtbl = ADDR(CardPicture_Vtable);
        }
        VCALL(slot, 4);
        if (picture != NULL) {
            slot->obj = picture;
            slot->prev = slot;
            slot->next = slot;
        }
    }
}

/* The card as it lies on the field, turned by the angle in degrees. Without 90, 180 or 270 it is the small picture. */
GAME_FN(0x41f2e0, THISCALL, uint32_t, CardArt_GetFieldPicture, (CardArt *self, int32_t angle)) {
    switch (angle) {
    case 90:
        FieldPicture_Create(self, &self->field_turned[0], 90);
        return CALL(CardPicture_Prepare, self->field_turned[0].obj);
    case 180:
        FieldPicture_Create(self, &self->field_turned[1], 180);
        return CALL(CardPicture_Prepare, self->field_turned[1].obj);
    case 270:
        FieldPicture_Create(self, &self->field_turned[2], 270);
        return CALL(CardPicture_Prepare, self->field_turned[2].obj);
    }
    return CALL(ImageList_Get, CardArt_MiniList, self->card);
}
