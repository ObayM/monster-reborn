#include "../types/game_mouse.h"
#include "../types/keys.h"
#include "../pictures.h"

/* arithmetic shift right by 8, on an entry of the fade table */
static uint32_t FadeByte(uint32_t word) {
    uint32_t out = word >> 8;
    if (word & 0x80000000u) out |= 0xff000000u;
    return out;
}

static void NextStage(uint8_t *self) {
    uint32_t stage = FIELD(uint32_t, self, 0x10);
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x10) = stage + 1u;
}

/* the second mouse button or the confirm key went down */
static int SkipPressed(void) {
    uint32_t obj = (uint32_t)Mouse_Object;
    uint32_t vtbl = *(uint32_t *)obj;
    uint32_t r = CALL_THIS(*(uint32_t *)(vtbl + MOUSE_IS_PRESSED2), obj);
    if ((r & 0xffu) != 0) return 1;

    obj = (uint32_t)Keys_Object;
    r = CALL(Keys_IsPressed, obj, KEY_CONFIRM);
    return (r & 0xffu) != 0;
}

/* advances a staged palette/overlay animation */
GAME_FN(0x444cd0, THISCALL, void, Match_DrawBanner, (uint8_t *self, uint32_t arg)) {
    uint32_t stage = FIELD(uint32_t, self, 0x10);
    if (stage > 5u) return;

    switch (stage) {
    case 0: {
        uint32_t step = FIELD(uint32_t, self, 0x14);
        uint32_t shade = FadeByte(((const uint32_t *)ADDR(Math_Cosines))[(step * 4u - 0x80u) & 0x1ffu]);

        CALL(Match_DrawBoard, self, arg, 0u, shade);

        uint32_t next = FIELD(uint32_t, self, 0x14) + 1u;
        FIELD(uint32_t, self, 0x14) = next;
        if (next == 0x20u) NextStage(self);
        return;
    }

    case 1: {
        uint32_t target = arg;

        CALL(Match_DrawBoard, self, target, 0u, 0x100u);

        uint32_t step = FIELD(uint32_t, self, 0x14);
        if ((int32_t)step < 0x20 && (step & 4u) == 0u) {
            uint32_t picture = CALL(ImageList_Get, self + 0x1c, 0u);
            uint32_t vtbl = *(uint32_t *)picture;
            uint32_t height = (uint32_t)self;
            uint32_t x;
            uint32_t y;
            uint32_t code;

            CALL_THIS(*(uint32_t *)(vtbl + 0x38), picture, &arg, &height);   /* arg's slot gets the width */

            x = 0x190u - (uint32_t)((int32_t)arg / 2);
            y = 0x12cu - (uint32_t)((int32_t)height / 2);
            code = (uint32_t)Match_DuelCount - 1u;

            CALL(Match_DrawResultMarks, self, target, code, x, y, 0x40u);
        }

        uint32_t next = FIELD(uint32_t, self, 0x14) + 1u;
        FIELD(uint32_t, self, 0x14) = next;
        if ((int32_t)next < 0x20) return;

        if (Match_Result != 0u) {
            NextStage(self);
            return;
        }
        if (SkipPressed()) {
            FIELD(uint8_t, self, 0x18) = 0;
        }
        return;
    }

    case 2: {
        uint32_t step = FIELD(uint32_t, self, 0x14);
        uint32_t old;

        CALL(Match_DrawBoard, self, arg, step << 3, 0x100);

        old = FIELD(uint32_t, self, 0x14);
        FIELD(uint32_t, self, 0x14) = old + 1u;
        if (old == 0x20u) NextStage(self);
        return;
    }

    case 3:
        CALL(Match_DrawBoard, self, arg, 0x100, 0x100);

        if (!SkipPressed()) return;
        if (Match_Result == 1u) {
            NextStage(self);
            return;
        }
        FIELD(uint8_t, self, 0x18) = 0;
        return;

    case 4: {
        uint32_t step = FIELD(uint32_t, self, 0x14);
        uint32_t shade = FadeByte(((const uint32_t *)ADDR(Math_Cosines))[(step << 2) & 0x1ffu]);

        CALL(Match_DrawBoard, self, arg, 0x100, shade);

        uint32_t next = FIELD(uint32_t, self, 0x14) + 1u;
        FIELD(uint32_t, self, 0x14) = next;
        if (next == 0x20u) NextStage(self);
        return;
    }

    case 5:
        FIELD(uint8_t, self, 0x18) = 0;
        return;

    default:
        return;
    }
}
