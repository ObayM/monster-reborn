#include "../types/card_view.h"
#include "../pictures.h"

/* Builds the hand picture on first use, turned half around for card 0xb4, then gets it ready to draw */
GAME_FN(0x41f130, THISCALL, uint32_t, CardArt_GetHandPicture, (CardArt *self, int32_t id)) {
    if (id == 0xb4) {
        if (self->hand_turned.obj == NULL) {
            CardPicture *picture = (CardPicture *)CALL(Mem_Alloc, sizeof(CardPicture));
            if (picture != NULL) {
                int32_t card = self->card;
                ImageList *list = (ImageList *)CardArt_FullList;
                CALL(Surface_Construct, &picture->surface);
                picture->angle = 0xb4;
                picture->scale = 0x8000;
                picture->dirty = 1;
                picture->list = list;
                picture->card = card;
                picture->surface.vtbl = ADDR(CardPicture_Vtable);
            }
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)self->hand_turned.vtbl, 4), &self->hand_turned);
            if (picture != NULL) {
                self->hand_turned.obj = picture;
                self->hand_turned.prev = &self->hand_turned;
                self->hand_turned.next = &self->hand_turned;
            }
        }
        return CALL(CardPicture_Prepare, self->hand_turned.obj);
    } else {
        if (self->hand.obj == NULL) {
            CardPicture *picture = (CardPicture *)CALL(Mem_Alloc, sizeof(CardPicture));
            if (picture != NULL) {
                int32_t card = self->card;
                ImageList *list = (ImageList *)CardArt_FullList;
                CALL(Surface_Construct, &picture->surface);
                picture->angle = 0;
                picture->scale = 0x8000;
                picture->dirty = 1;
                picture->list = list;
                picture->card = card;
                picture->surface.vtbl = ADDR(CardPicture_Vtable);
            }
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)self->hand.vtbl, 4), &self->hand);
            if (picture != NULL) {
                self->hand.obj = picture;
                self->hand.prev = &self->hand;
                self->hand.next = &self->hand;
            }
        }
        return CALL(CardPicture_Prepare, self->hand.obj);
    }
}
