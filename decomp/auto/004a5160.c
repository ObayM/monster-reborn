#include "../decomp.h"

/* release a ref-counted string buffer (count byte at ptr-1) */
static void StrRelease_4a5160(uint32_t *field) {
    uint32_t text = field[0];
    if (text != 0) {
        uint8_t users = FIELD(uint8_t, (void *)text, -1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            FIELD(uint8_t, (void *)text, -1) = (uint8_t)(users - 1);
        }
    }
}

/* destructor: sets the vtable, closes any search still open, frees pattern, folder and archive path */
GAME_FN(0x4a5160, THISCALL, void, FileFinder_Destruct, (uint32_t *self)) {
    self[0] = ADDR(FileFinder_Vtable);
    CALL(FileFinder_Close, self);

    StrRelease_4a5160(&self[0x11]);             /* archive_path */
    self[0x11] = 0;
    self[0x12] = 0;
    self[0x13] = 0;

    StrRelease_4a5160(&self[6]);                /* folder */
    self[6] = 0;
    self[7] = 0;
    self[8] = 0;

    StrRelease_4a5160(&self[2]);                /* pattern */
    self[2] = 0;
    self[3] = 0;
    self[4] = 0;
}
