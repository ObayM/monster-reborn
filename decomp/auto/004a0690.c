#include "../types/canvas.h"
#include "../types/image_list.h"

/* deletes the canvas it owns through its virtual destructor */
GAME_FN(0x4a0690, THISCALL, void, OwnedPtr_DeleteCanvas, (OwnedPtr *self)) {
    if (self->owns) {
        void *canvas = self->ptr;
        if (canvas) {
            VCALL(canvas, CANVAS_DELETE, 1);
        }
    }
}
