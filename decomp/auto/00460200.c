#include "../types/janken.h"

/* draw/update handler: updates state counter and issues renderer draw calls */
GAME_FN(0x460200, THISCALL, void, Janken_DrawTurnChoice, (Janken *self, uint32_t *device)) {
    /* slot the callee writes the picked image index back through, and the rectangle buffer */
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0x30);
    uint32_t *rect = (uint32_t *)((uint8_t *)guest_frame() + 0x1c);
    uint32_t *pictures = (uint32_t *)&self->pictures;

    /* which hand belongs to the coming turn, or nothing chosen yet */
    int32_t choice = self->turn_choice;
    uint32_t turn;
    int32_t state;

    if (choice < 0) turn = 0xffffffffu;
    else turn = (uint32_t)choice ^ Duel_SetupSeat;

    state = self->state;

    if (state == 5) {
        int32_t rise;
        int32_t timer;
        int32_t fade;
        uint32_t wanted;
        uint32_t image;
        uint32_t surface;
        uint32_t upper_y;

        self->unknown_9c = 400;
        timer = self->timer;
        if (timer < 0x80) {
            rise = 0;
        } else {
            uint32_t angle = (uint32_t)(timer - 0x100) & 0x1ffu;
            rise = (int32_t)((uint32_t)GAME_VAR(int32_t, ADDR(Math_Cosines) + (int32_t)(angle * 4)) *
                             (uint32_t)self->card_height);
            rise >>= 16;
        }

        upper_y = (uint32_t)self->upper_top - (uint32_t)self->card_height + (uint32_t)rise;
        CALL(Janken_DrawTurnFrame, self, device, 0, self->left, upper_y, 0x100);

        fade = 0xff;
        timer = self->timer;
        if (timer <= 0xff) fade = timer;

        *slot = 7;
        VCALL(FIELD(uint32_t, self, 0x60), 0, slot);

        wanted = *slot;
        VCALL(pictures, 8, wanted, 0xffffffffu);

        image = *slot;
        FIELD(uint32_t, FIELD(uint32_t, self, 0x38), image * 4) = 0;
        surface = FIELD(uint32_t, FIELD(uint32_t, self, 0x70), image * 8 + 4);

        VCALL(device, 0x18, surface, self->left, self->upper_bottom, fade, 0, 0, 0);

        CALL(Janken_DrawTurnFrame, self, device, 1, self->left,
             (uint32_t)self->lower_bottom - (uint32_t)rise, 0x100);
        return;
    }

    if (state == 6) {
        uint32_t wanted;
        uint32_t image;
        uint32_t surface;

        self->unknown_9c += (int32_t)((uint32_t)(turn == 1) - (uint32_t)(turn == 0));

        CALL(Janken_DrawTurnFrame, self, device, 0, self->left, self->upper_top, 0x100);

        *slot = 7;
        VCALL(FIELD(uint32_t, self, 0x60), 0, slot);

        wanted = *slot;
        VCALL(pictures, 8, wanted, 0xffffffffu);

        image = *slot;
        FIELD(uint32_t, FIELD(uint32_t, self, 0x38), image * 4) = 0;
        surface = FIELD(uint32_t, FIELD(uint32_t, self, 0x70), image * 8 + 4);

        VCALL(device, 0xc, surface, self->left, self->upper_bottom, 0, 0, 0);

        CALL(Janken_DrawTurnFrame, self, device, 1, self->left, self->lower_top, 0x100);
        return;
    }

    if (state != 7) return;

    {
        uint32_t fading = (turn == 0);
        int32_t timer;
        int32_t slide;
        int32_t slid;
        uint32_t wanted;
        uint32_t image;
        uint32_t surface;
        uint32_t slide_y;
        uint32_t fade;
        int32_t rest_top;
        int32_t half_height;
        int32_t meet;

        self->unknown_9c += (int32_t)((uint32_t)(turn == 1) - fading);

        timer = self->timer;
        slide = (int32_t)((uint32_t)timer - 0x80u);
        if (slide < 0) slid = 0;
        else if (slide > 0x80) slid = 0x80;
        else slid = slide;

        rect[1] = self->upper_top;
        rect[0] = self->left;
        rect[3] = self->lower_bottom;
        rect[2] = self->right;

        VCALL(device, 0x44, rect);

        if (self->state >= 6) {
            *slot = 0x29;
            VCALL(FIELD(uint32_t, self, 0x60), 0, slot);

            wanted = *slot;
            VCALL(pictures, 8, wanted, 0xffffffffu);

            image = *slot;
            FIELD(uint32_t, FIELD(uint32_t, self, 0x38), image * 4) = 0;
            surface = FIELD(uint32_t, FIELD(uint32_t, self, 0x70), image * 8 + 4);

            VCALL(device, 0xc, surface, 0xc8, self->upper_bottom, 0, 0, 0);

            *slot = 0x2a;
            VCALL(FIELD(uint32_t, self, 0x60), 0, slot);

            wanted = *slot;
            VCALL(pictures, 8, wanted, 0xffffffffu);

            image = *slot;
            FIELD(uint32_t, FIELD(uint32_t, self, 0x38), image * 4) = 0;
            surface = FIELD(uint32_t, FIELD(uint32_t, self, 0x70), image * 8 + 4);

            VCALL(device, 0xc, surface, 0x226, self->upper_bottom, 0, 0, 0);
        }

        timer = self->timer;
        if (timer < 0x80) {
            uint32_t fade = ((uint32_t)0x80 - (uint32_t)timer) << 1;

            *slot = 7;
            VCALL(FIELD(uint32_t, self, 0x60), 0, slot);

            wanted = *slot;
            VCALL(pictures, 8, wanted, 0xffffffffu);

            image = *slot;
            FIELD(uint32_t, FIELD(uint32_t, self, 0x38), image * 4) = 0;
            surface = FIELD(uint32_t, FIELD(uint32_t, self, 0x70), image * 8 + 4);

            VCALL(device, 0x18, surface, self->left, self->upper_bottom, fade, 0, 0, 0);
        }

        timer = self->timer;
        slide_y = turn ? (uint32_t)self->upper_top : (uint32_t)self->lower_top;
        fade = ((uint32_t)0x80 - (uint32_t)timer) << 1;

        CALL(Janken_DrawTurnFrame, self, device, fading, self->left, slide_y, fade);

        rest_top = turn ? self->lower_top : self->upper_top;
        half_height = self->card_height / 2;

        meet = (int32_t)(((uint32_t)300 - (uint32_t)half_height - (uint32_t)rest_top) * (uint32_t)slid);
        meet = meet / 128;

        CALL(Janken_DrawTurnFrame, self, device, turn, self->left,
             (uint32_t)meet + (uint32_t)rest_top, 0x100);
    }
}
