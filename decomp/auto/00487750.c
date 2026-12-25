#include "../types/card_view.h"
#include "../types/place_marks.h"

/* returns the mark's spot, refreshing it from the card lying there when that view is active */
GAME_FN(0x487750, THISCALL, uint32_t, FusionMark_GetSpot, (FusionMark *mark)) {
    CardView *view = (CardView *)mark->place;

    if (view->active != 0) {
        uint16_t *out = (uint16_t *)((uint8_t *)guest_frame() + 2);
        uint16_t *spot = (uint16_t *)CALL(CardView_GetSpot, view, out);
        mark->spot = *spot;
    }
    return (uint32_t)&mark->spot;
}
