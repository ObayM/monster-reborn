#include "../types/image_list.h"

/* stores a byte at offset 0x48 of the object */
GAME_FN(0x40dd80, THISCALL, void, ImageList_SetFlag, (ImageList *self, uint8_t value)) {
    self->flag = value;
}
