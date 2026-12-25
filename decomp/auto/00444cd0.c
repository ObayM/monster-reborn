#include "../types/game_mouse.h"
#include "../types/keys.h"
#include "../types/match.h"
#include "../pictures.h"

/* one step of a fade: a sine table entry down to 0..0x100, with the sign kept */
static uint32_t FadeByte(uint32_t word) {
    uint32_t out = word >> 8;
    if (word & 0x80000000u) out |= 0xff000000u;
    return out;
}

static void NextStage(MatchBanner *self) {
    uint32_t stage = self->stage;
    self->frame = 0;
    self->stage = stage + 1u;
}

/* the second mouse button or the confirm key went down */
static int SkipPressed(void) {
    GameMouse *mouse = Mouse_Object;
    uint32_t pressed = VCALL(mouse, MOUSE_IS_PRESSED2);
    if ((pressed & 0xffu) != 0) return 1;

    pressed = CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM);
    return (pressed & 0xffu) != 0;
}

/* shows the board between duels: fades in, flashes the result, scrolls, waits for a press and fades out */
GAME_FN(0x444cd0, THISCALL, void, Match_DrawBanner, (MatchBanner *self, uint32_t dst)) {
    uint32_t stage = self->stage;
    if (stage > 5u) return;

    switch (stage) {
    case 0: {
        uint32_t frame = self->frame;
        uint32_t shade = FadeByte(Math_Cosines[(frame * 4u - 0x80u) & 0x1ffu]);

        CALL(Match_DrawBoard, self, dst, 0u, shade);

        uint32_t next = self->frame + 1u;
        self->frame = next;
        if (next == 0x20u) NextStage(self);
        return;
    }

    case 1: {
        uint32_t target = dst;

        CALL(Match_DrawBoard, self, target, 0u, 0x100u);

        uint32_t frame = self->frame;
        if ((int32_t)frame < 0x20 && (frame & 4u) == 0u) {
            uint32_t picture = CALL(ImageList_Get, &self->pictures, 0u);
            uint32_t table = *(uint32_t *)picture;
            uint32_t height = (uint32_t)self;

            CALL_THIS(FIELD(uint32_t, table, SURFACE_GET_SIZE), picture, &dst, &height);   /* dst's slot gets the width */

            uint32_t x = 0x190u - (uint32_t)((int32_t)dst / 2);
            uint32_t y = 0x12cu - (uint32_t)((int32_t)height / 2);
            uint32_t duel = (uint32_t)Match_DuelCount - 1u;

            CALL(Match_DrawResultMarks, self, target, duel, x, y, 0x40u);
        }

        uint32_t next = self->frame + 1u;
        self->frame = next;
        if ((int32_t)next < 0x20) return;

        if (Match_Result != 0u) {
            NextStage(self);
            return;
        }
        if (SkipPressed()) {
            self->running = 0;
        }
        return;
    }

    case 2: {
        uint32_t frame = self->frame;

        CALL(Match_DrawBoard, self, dst, frame << 3, 0x100);

        uint32_t old = self->frame;
        self->frame = old + 1u;
        if (old == 0x20u) NextStage(self);
        return;
    }

    case 3:
        CALL(Match_DrawBoard, self, dst, 0x100, 0x100);

        if (!SkipPressed()) return;
        if (Match_Result == 1u) {
            NextStage(self);
            return;
        }
        self->running = 0;
        return;

    case 4: {
        uint32_t frame = self->frame;
        uint32_t shade = FadeByte(Math_Cosines[(frame << 2) & 0x1ffu]);

        CALL(Match_DrawBoard, self, dst, 0x100, shade);

        uint32_t next = self->frame + 1u;
        self->frame = next;
        if (next == 0x20u) NextStage(self);
        return;
    }

    case 5:
        self->running = 0;
        return;

    default:
        return;
    }
}
