#include "../types/deck_table.h"

/* clears the state and the press position of the selection box */
GAME_FN(0x46aa60, THISCALL, void, SelectBox_Reset, (char *self)) {
    SelectBox *box = (SelectBox *)self;
    box->state = 0;
    box->press_y = 0;
    box->press_x = 0;
    FIELD(uint32_t, box, 0x158) = 0;
}
