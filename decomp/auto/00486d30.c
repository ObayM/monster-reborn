#include "../types/place_marks.h"

/* true while any tribute or fusion mark still animates */
GAME_FN(0x486d30, CDECLCALL, uint32_t, PlaceMarks_IsBusy, (void)) {
    PlaceMarks *marks = PlaceMarks_Instance;
    SharedRef *mark = (SharedRef *)marks->marks.first;
    SharedRef *end = (SharedRef *)marks->marks.last;

    while (mark != end) {
        uint32_t busy = VCALL(mark->obj, PLACEMARK_IS_BUSY) & 0xff;
        mark++;
        if (busy)
            return 1;
    }
    return 0;
}
