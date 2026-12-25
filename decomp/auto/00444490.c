#include "../types/duel.h"
#include "../pictures.h"
#include "../types/std.h"

/* the parts of the panel that shows how the last duel ended; picture() knows the fields of the picture list */
struct ResultPanel {
    uint8_t pad0[4];
    uint8_t shown;              /* 0x04  cleared once the animation is over */
    uint8_t pad5[0xb];
    uint32_t fade;              /* 0x10  how far the fade has gone */
    uint8_t running;            /* 0x14  the fade timer is in use */
    uint8_t pad15[3];
    uint8_t pictures[1];        /* 0x18 */
};
_Static_assert(offsetof(struct ResultPanel, shown) == 0x4 && offsetof(struct ResultPanel, fade) == 0x10
    && offsetof(struct ResultPanel, running) == 0x14 && offsetof(struct ResultPanel, pictures) == 0x18,
    "ResultPanel");

/* Animates the last result while its fade timer runs; the picture depends on how the last duel ended. */
GAME_FN(0x444490, THISCALL, uint32_t, Match_DrawLastResult, (struct ResultPanel *self, void *arg)) {
    if (self->running != 0) {
        self->fade += 16;
    }

    int32_t result = (int32_t)GAME_VAR(uint8_t, 0x5f3257 + (uint32_t)Match_DuelCount) - 1;
    uint32_t lost = CALL(Net_IsLost);
    if (lost != 0) {
        result = RESULT_DRAW;
    }

    uint32_t fade = 256 - self->fade;
    if ((int32_t)fade <= 0 || result < 0) {
        self->shown = 0;
        return lost;
    }

    uint32_t slot = (uint32_t)result;
    uint32_t entry = picture(self->pictures, &slot);
    return VCALL(arg, 0x50, entry, 400, 300, 0, fade);
}
