#include "../types/picture.h"

/* Tries bitmap, OLE and plug-in in turn; nonzero if none took the file. */
GAME_FN(0x546350, THISCALL, uint32_t, Picture_Load, (Picture *self, uint32_t arg)) {
    if (VCALL(self, PICTURE_LOAD_BMP, arg) == 0) {
        return 0;
    }
    if (VCALL(self, PICTURE_LOAD_OLE, arg) == 0) {
        return 0;
    }
    return VCALL(self, PICTURE_LOAD_PLUGIN, arg) != 0;
}
