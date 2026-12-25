#include "../types/place_marks.h"

/* busy while the animation has not run to its end */
GAME_FN(0x487790, THISCALL, uint32_t, FusionMark_IsBusy, (FusionMark *mark)) {
    return mark->released != 0 && mark->time < 0x180;
}
