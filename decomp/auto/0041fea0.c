#include "../types/chain_mark.h"

/* resumes the mark over a card, found by its spot when there is no chain number, otherwise by number */
GAME_FN(0x41fea0, THISCALL, void, ChainMarks_Resume,
        (ChainMarks *self, uint32_t player, uint32_t position, uint32_t number)) {
    SharedRef *end = (SharedRef *)self->marks.last;
    for (SharedRef *ref = (SharedRef *)self->marks.first; ref != end; ref++) {
        ChainMark *mark = (ChainMark *)ref->obj;
        if (number == 0) {
            if (mark->spot.player == player && mark->spot.index + mark->spot.place == position) {
                CALL(ChainMark_Resume, mark);
                return;
            }
        }
        if (mark->number == number) {
            CALL(ChainMark_Resume, mark);
            return;
        }
    }
}
