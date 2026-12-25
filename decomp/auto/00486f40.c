#include "../types/place_marks.h"

GAME_FN(0x486f40, THISCALL, uint32_t, TributeMark_GetSpot, (TributeMark *self)) {
    return (uint32_t)&self->spot;
}
