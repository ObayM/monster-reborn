#include "../types/image_list.h"

/* destroys the owned object if there is one */
GAME_FN(0x55d560, THISCALL, void, OwnedPtr_Destruct, (OwnedPtr *self)) {
    if (self->owns != 0 && self->ptr != 0) {
        VCALL(self->ptr, 0, 1);
    }
}
