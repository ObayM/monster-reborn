#include "../types/canvas.h"

/* destructor: resets vtables, calls base cleanup, frees the row buffer if owned */
GAME_FN(0x497890, THISCALL, void, Canvas_Destruct, (Canvas *canvas)) {
    canvas->vtbl = ADDR(Canvas_BaseVtable);
    CALL(Canvas_Release, canvas);
    canvas->rows.vtbl = ADDR(OwnedArray_RowsVtable);
    if (canvas->rows.data != 0 && canvas->rows.owns != 0) {
        CALL(Mem_Free, canvas->rows.data);
        canvas->rows.owns = 0;
    }
    canvas->rows.data = 0;
}
