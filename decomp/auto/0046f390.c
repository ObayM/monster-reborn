#include "../types/deck_card_info.h"
#include "../pictures.h"

/* The card picture, turning over when the card changes. */
GAME_FN(0x46f390, THISCALL, void, DeckCardInfo_DrawCard, (DeckCardInfo *self, Surface *dst)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t scaled_size = (uint32_t)(frame + 0x10);
    uint32_t width_slot = (uint32_t)(frame + 0x18);
    uint32_t height_slot = (uint32_t)(frame + 0x1c);
    uint32_t card_slot = (uint32_t)(frame + 0x24);
    int32_t state = self->turn_state;

    if (state == 1) {
        int32_t time = (int32_t)(self->turn_time + 0x10u);
        self->turn_time = time;
        if (time >= 0x100) {
            time = 0x100;
        }
        self->turn_time = time;

        if (time > 0x80) {
            int32_t previous = self->previous_card;
            if (previous > 0 && previous != self->info.card) {
                uint32_t list = (uint32_t)CardArt_FullList;
                uint32_t vtbl = FIELD(uint32_t, list, 0);
                CALL_THIS(FIELD(uint32_t, vtbl, 0x0c), list, previous);
            }
            self->previous_card = self->info.card;
        }

        if (self->turn_time == 0x100) {
            self->turn_state = 2;
        }
    } else if (state == 3) {
        int32_t raw = self->turn_time - 0x10;
        self->turn_time = raw;

        int32_t time = (raw <= 0) ? 0 : raw;
        self->turn_time = time;

        if (time < 0x80) {
            int32_t previous = self->previous_card;
            if (previous > 0 && previous != self->info.card) {
                uint32_t list = (uint32_t)CardArt_FullList;
                uint32_t vtbl = FIELD(uint32_t, list, 0);
                CALL_THIS(FIELD(uint32_t, vtbl, 0x0c), list, previous);
            }
            self->previous_card = self->info.card;
        }

        if (self->turn_time == 0) {
            self->turn_state = 4;
        }
    }

    uint32_t list = (uint32_t)CardArt_FullList;

    FIELD(uint32_t, frame, 0x10) = (uint32_t)self->previous_card;
    uint32_t holder = FIELD(uint32_t, list, 0x50);
    uint32_t vtbl = FIELD(uint32_t, holder, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 0), holder, scaled_size);

    uint32_t index = FIELD(uint32_t, frame, 0x10);
    vtbl = FIELD(uint32_t, list, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 0x08), list, index, 0xffffffffu);

    uint32_t use_counts = FIELD(uint32_t, list, 0x28);
    index = FIELD(uint32_t, frame, 0x10);
    FIELD(uint32_t, use_counts, index * 4u) = 0;

    uint32_t picture_slots = FIELD(uint32_t, list, 0x60);
    index = FIELD(uint32_t, frame, 0x10);
    uint32_t surface = FIELD(uint32_t, picture_slots, index * 8u + 4u);
    vtbl = FIELD(uint32_t, surface, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 0x38), surface, width_slot, height_slot);

    int32_t turn_time = self->turn_time;

    if (turn_time == -1) {
        vtbl = FIELD(uint32_t, dst, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0x0c), dst, &self->picture, 0, 0, 0, 0, 0);
        return;
    }

    if (turn_time == 0 || turn_time == 0x100) {
        /* the turn is over: lay the back and the card onto the panel's own picture */
        uint32_t back_object = (uint32_t)self->pictures.list.ref.obj;
        uint32_t layout = (uint32_t)&self->pictures;

        FIELD(uint32_t, frame, 0x10) = 0;
        vtbl = FIELD(uint32_t, back_object, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0), back_object, scaled_size);

        index = FIELD(uint32_t, frame, 0x10);
        vtbl = FIELD(uint32_t, layout, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0x08), layout, index, 0xffffffffu);

        use_counts = FIELD(uint32_t, layout, 0x28);
        index = FIELD(uint32_t, frame, 0x10);
        FIELD(uint32_t, use_counts, index * 4u) = 0;

        picture_slots = FIELD(uint32_t, layout, 0x60);
        index = FIELD(uint32_t, frame, 0x10);
        uint32_t back = FIELD(uint32_t, picture_slots, index * 8u + 4u);
        CALL(Surface_BlitConvert, &self->picture, back, 0, 0, 0, 0, 0);

        list = (uint32_t)CardArt_FullList;
        FIELD(uint32_t, frame, 0x10) = (uint32_t)self->previous_card;
        holder = FIELD(uint32_t, list, 0x50);
        vtbl = FIELD(uint32_t, holder, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0), holder, scaled_size);

        index = FIELD(uint32_t, frame, 0x10);
        vtbl = FIELD(uint32_t, list, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0x08), list, index, 0xffffffffu);

        use_counts = FIELD(uint32_t, list, 0x28);
        index = FIELD(uint32_t, frame, 0x10);
        FIELD(uint32_t, use_counts, index * 4u) = 0;

        picture_slots = FIELD(uint32_t, list, 0x60);
        index = FIELD(uint32_t, frame, 0x10);
        back = FIELD(uint32_t, picture_slots, index * 8u + 4u);
        CALL(Surface_BlitConvert, &self->picture, back, 7, 0x59, 0, 0, 0);

        vtbl = FIELD(uint32_t, dst, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0x0c), dst, &self->picture, 0, 0, 0, 0, 0);

        self->turn_time = -1;
        return;
    }

    /* mid-turn: the back of a card first, then the card turned by the angle the turn time gives */
    uint32_t back_object = (uint32_t)self->pictures.list.ref.obj;
    uint32_t layout = (uint32_t)&self->pictures;

    FIELD(uint32_t, frame, 0x10) = 0;
    vtbl = FIELD(uint32_t, back_object, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 0), back_object, scaled_size);

    index = FIELD(uint32_t, frame, 0x10);
    vtbl = FIELD(uint32_t, layout, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 0x08), layout, index, 0xffffffffu);

    use_counts = FIELD(uint32_t, layout, 0x28);
    index = FIELD(uint32_t, frame, 0x10);
    FIELD(uint32_t, use_counts, index * 4u) = 0;

    picture_slots = FIELD(uint32_t, layout, 0x60);
    index = FIELD(uint32_t, frame, 0x10);
    uint32_t back = FIELD(uint32_t, picture_slots, index * 8u + 4u);

    vtbl = FIELD(uint32_t, dst, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 0x0c), dst, back, 0, 0, 0, 0, 0);

    int32_t angle = self->turn_time;
    list = (uint32_t)CardArt_FullList;
    uint32_t angle_index;
    int32_t scale;

    if (angle >= 0x80) {
        angle_index = ((uint32_t)angle - 0x100u) & 0x1ffu;

        FIELD(uint32_t, frame, 0x24) = (uint32_t)self->previous_card;
        scale = FIELD(int32_t, ADDR(Math_Cosines), angle_index * 4u);

        int32_t height = FIELD(int32_t, frame, 0x1c);
        FIELD(uint32_t, frame, 0x14) = (uint32_t)height;

        int32_t width = FIELD(int32_t, frame, 0x18);
        int32_t product = (int32_t)((uint32_t)scale * (uint32_t)width);
        int32_t scaled_width = product >> 16;
        FIELD(uint32_t, frame, 0x10) = (uint32_t)scaled_width;
    } else {
        angle_index = (0u - (uint32_t)angle) & 0x1ffu;
        int32_t shown_card = self->previous_card;

        scale = FIELD(int32_t, ADDR(Math_Cosines), angle_index * 4u);

        int32_t height = FIELD(int32_t, frame, 0x1c);
        FIELD(uint32_t, frame, 0x14) = (uint32_t)height;

        int32_t width = FIELD(int32_t, frame, 0x18);
        int32_t product = (int32_t)((uint32_t)scale * (uint32_t)width);
        int32_t scaled_width = product >> 16;
        FIELD(uint32_t, frame, 0x10) = (uint32_t)scaled_width;

        FIELD(uint32_t, frame, 0x24) = (uint32_t)shown_card;
    }

    holder = FIELD(uint32_t, list, 0x50);
    vtbl = FIELD(uint32_t, holder, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 0), holder, card_slot);

    index = FIELD(uint32_t, frame, 0x24);
    vtbl = FIELD(uint32_t, list, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 0x08), list, index, 0xffffffffu);

    use_counts = FIELD(uint32_t, list, 0x28);
    index = FIELD(uint32_t, frame, 0x24);
    FIELD(uint32_t, use_counts, index * 4u) = 0;

    picture_slots = FIELD(uint32_t, list, 0x60);

    int32_t scaled_width = FIELD(int32_t, frame, 0x10);
    int32_t width = FIELD(int32_t, frame, 0x18);
    int32_t scaled_half = (scaled_width - (scaled_width >> 31)) >> 1;
    int32_t width_half = (width - (width >> 31)) >> 1;
    int32_t x = width_half - scaled_half + 7;

    int32_t faded = (int32_t)((uint32_t)scale * 207u);
    int32_t shifted = faded >> 16;
    uint32_t fade = (uint32_t)shifted;
    fade = (fade & 0xffffff00u) | ((fade + 0x30u) & 0xffu);

    uint32_t shown_card = FIELD(uint32_t, frame, 0x24);
    uint32_t turned = FIELD(uint32_t, picture_slots, shown_card * 8u + 4u);
    vtbl = FIELD(uint32_t, dst, 0);

    CALL_THIS(FIELD(uint32_t, vtbl, 0x18), dst, turned, x, 0x59, fade, 0, scaled_size, 0);
}
