#include "../types/image_list.h"
#include "../pictures.h"

/* deletes the picture it owns through vtable slot 0x18 */
GAME_FN(0x4a06b0, THISCALL, void, OwnedPtr_DeletePicture, (OwnedPtr *self)) {
    if (self->owns) {
        void *picture = self->ptr;
        if (picture) {
            VCALL(picture, 0x18, 1);
        }
    }
}
