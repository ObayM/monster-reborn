#include "../types/tutorial.h"

/* selects the left or right bustup tutorial file, loads it, and records the selection */
GAME_FN(0x48cbd0, THISCALL, uint32_t, TutorialBustUp_SetSide, (TutorialBustUp *self, int32_t side)) {
    uint32_t path;
    if (side == 0) {
        path = STR(0x5ec834, "tutorial/bustup_l.txt");
    } else if (side == 1) {
        path = STR(0x5ec81c, "tutorial/bustup_r.txt");
    } else {
        path = ORIG_STACK(uint32_t, 8 + side * 4);
    }

    uint32_t result = CALL(ImageList_LoadGameFile, &self->pictures.list, path);
    self->side = side;
    self->shown = 1;
    return result;
}
