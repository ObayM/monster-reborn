#include "../types/place_marks.h"

GAME_FN(0x487780, THISCALL, void, PlaceMark_Release, (FusionMark *mark)) {
    mark->released = 1;
}
