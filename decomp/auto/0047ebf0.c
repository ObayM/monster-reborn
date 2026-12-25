#include "../types/card_album.h"

/* the slots of the original frame that the arrow pictures are looked up in */
typedef struct ArrowFrame {
    uint32_t unused_00;
    uint32_t left_slot;
    int32_t left_position;
    uint32_t unused_0c;
    uint32_t right_slot;    /* holds the target's vtable while the left arrow is drawn */
} ArrowFrame;

/* draws the two page arrows where the scene layout puts them, each packed there as x * 1000 + y */
GAME_FN(0x47ebf0, THISCALL, void, CardAlbum_DrawPageArrows, (CardAlbum *self, uint32_t dest)) {
    if (!self->has_older)
        return;

    ArrowFrame *frame = (ArrowFrame *)(uintptr_t)guest_frame();
    Layout *pictures = &self->pictures;

    uint32_t look = self->filter == 0 ? 2 : self->pointed == ALBUM_NEWEST;
    int32_t position = FIELD(int32_t, pictures->list.names, look * 8 + 0x6c);
    frame->left_slot = look + 13;
    frame->left_position = position;
    VCALL(pictures->list.ref.obj, 0, &frame->left_slot);
    VCALL(pictures, 8, frame->left_slot, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[frame->left_slot] = 0;
    frame->right_slot = FIELD(uint32_t, dest, 0);
    CALL_THIS(FIELD(uint32_t, frame->right_slot, SURFACE_DRAW), dest,
              ((OwnedPtr *)pictures->list.images.first)[frame->left_slot].ptr,
              position / 1000, position % 1000, 0, 0, 0);

    look = self->filter != 0 ? 2 : self->pointed == ALBUM_ALL;
    uint32_t entry = look + 16;
    uint8_t *names = (uint8_t *)pictures->list.names;
    frame->right_slot = entry;
    position = FIELD(int32_t, names, entry * 8 + 4);
    VCALL(pictures->list.ref.obj, 0, &frame->right_slot);
    VCALL(pictures, 8, frame->right_slot, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[frame->right_slot] = 0;
    VCALL(dest, SURFACE_DRAW, ((OwnedPtr *)pictures->list.images.first)[frame->right_slot].ptr,
          position / 1000, position % 1000, 0, 0, 0);
}
