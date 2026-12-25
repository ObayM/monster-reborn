#include "../types/asset_list.h"
#include "../types/match.h"

static Surface *take_picture(MatchBanner *self, int32_t *slot) {
    uint32_t *numbers = (uint32_t *)self->pictures.list.ref.obj;
    uint32_t *numbers_vtbl = (uint32_t *)*numbers;
    *slot = 0;
    CALL_THIS(numbers_vtbl[0], numbers, slot);
    int32_t index = *slot;
    VCALL(&self->pictures, ASSETLIST_USE, index, 0xffffffffu);
    FIELD(uint32_t *, &self->pictures, 0x28)[index] = 0;
    return (Surface *)((OwnedPtr *)self->pictures.list.images.first)[index].ptr;
}

/* while the banner is at rest, marks its first picture to keep its pixels and draws the results onto it */
GAME_FN(0x444c10, THISCALL, void, Match_UpdateBanner, (MatchBanner *self)) {
    int32_t *slot = (int32_t *)((uint8_t *)guest_frame() + 0x10);

    if (self->stage != 0 || self->frame != 0)
        return;

    take_picture(self, slot)->keep_pixels = 1;

    int32_t count = Match_DuelCount;
    for (int32_t i = 0; i < count; i++) {
        Surface *board = take_picture(self, slot);
        CALL(Match_DrawResultMarks, self, board, i, 0, 0, 0);
    }
}
