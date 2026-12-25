#include "../types/janken.h"
#include "../types/surface.h"

/* looks up a hand frame in the picture list and has it loaded */
static void Prepare_Hand(Janken *self, uint32_t *slot, uint32_t frame) {
    ImageList *list = &self->pictures.list;
    uint32_t drawer = (uint32_t)list->ref.obj;
    *slot = frame;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, drawer, 0), 0), drawer, slot);
    VCALL(list, 8, *slot, 0xffffffff);
    FIELD(uint32_t, FIELD(uint32_t, list, 0x28), *slot * 4) = 0;
}

static uint32_t Hand_Image(Janken *self, uint32_t slot) {
    OwnedPtr *images = (OwnedPtr *)self->pictures.list.images.first;
    return (uint32_t)images[slot].ptr;
}

/* the sizes go in as pointers because the get-size call may or may not write them */
static void Hand_Size(Janken *self, uint32_t slot, int32_t *width, int32_t *height) {
    uint32_t image = Hand_Image(self, slot);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, image, 0), SURFACE_GET_SIZE), image, width, height);
}

/* Draws the two hands of the janken screen while their reels spin, and the round marker once shown */
GAME_FN(0x45fa60, THISCALL, void, Janken_DrawHands, (Janken *self, uint32_t target, uint32_t alpha)) {
    int32_t state = self->state;
    uint32_t slot;

    if (state < 3) return;
    int32_t blend = 0x100;
    if (state == 3) {
        blend = self->timer;
        if (blend < 0) blend = -blend;
    }
    int flag = state > 4 || (state == 4 && self->timer > 8);
    VCALL(target, 0x44, alpha);

    if (blend == 0x100) {
        /* the sizes start as whatever their slots held */
        int32_t width = blend, height = (int32_t)alpha;
        int32_t marker_y = 0;
        uint32_t add = (flag && self->result == 1) ? 1 : 0;
        uint32_t frame = add + (self->pick % 3) * 5 + 0xd;
        Prepare_Hand(self, &slot, frame);
        Hand_Size(self, slot, &width, &height);
        Prepare_Hand(self, &slot, frame);
        VCALL(target, 0x4c, Hand_Image(self, slot), 400 - width / 2,
              self->lower_bottom - height + 0x20, 0, 0, 0);
        int32_t result = self->result;
        if (result == 1) {
            marker_y = self->lower_bottom - height / 2 + 0x20;
        }
        add = (flag && result == 2) ? 1 : 0;
        frame = add + (self->other_pick % 3) * 5 + 0xd;
        Prepare_Hand(self, &slot, frame);
        Hand_Size(self, slot, &width, &height);
        Prepare_Hand(self, &slot, frame);
        CALL(Sprite_DrawBlendedRotated, target, Hand_Image(self, slot), 0x190,
             height / 2 + self->upper_top - 0x20, 0x100, 0x10000, 0x10000, 0x100);
        if (self->result == 2) {
            marker_y = height / 2 + self->upper_top - 0x20;
        }
        if (flag && marker_y != 0) {
            Prepare_Hand(self, &slot, 0x1c);
            Hand_Size(self, slot, &width, &height);
            Prepare_Hand(self, &slot, 0x1c);
            VCALL(target, 0x4c, Hand_Image(self, slot), 400 - width / 2,
                  marker_y - height / 2, 0, 0, 0);
        }
    } else if (blend > 0x80) {
        int32_t width, height;
        uint32_t frame = (self->pick % 3) * 5 + 0xd;
        Prepare_Hand(self, &slot, frame);
        Hand_Size(self, slot, &width, &height);
        Prepare_Hand(self, &slot, frame);
        int32_t half = blend / 2;
        int32_t slide = blend - 0x80;
        int32_t shown = (int32_t)((uint32_t)slide * (uint32_t)height) / 128;
        CALL(Surface_DrawRotated, target, Hand_Image(self, slot), 0x190,
             self->lower_bottom - shown + height / 2 + 0x20, 0x80 - half, 0x10000, 0x10000, alpha);
        frame = (self->other_pick % 3) * 5 + 0xd;
        Prepare_Hand(self, &slot, frame);
        Hand_Size(self, slot, &width, &height);
        Prepare_Hand(self, &slot, frame);
        shown = (int32_t)((uint32_t)slide * (uint32_t)height) / 128;
        CALL(Surface_DrawRotated, target, Hand_Image(self, slot), 0x190,
             shown + self->upper_top + height / 2 - height - 0x20, 0x180 - half,
             0x10000, 0x10000, alpha);
    }
}
