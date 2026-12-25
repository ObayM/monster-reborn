#include "../types/game_file.h"

/* destructor: closes the file, releases the refcounted path text and leaves the base vtable behind */
GAME_FN(0x540e80, THISCALL, void, GameFile_Destruct, (GameFile *self)) {
    char *users;
    char count;
    self->vtbl = ADDR(GameFile_Vtable);
    CALL(GameFile_Close, self);
    if (self->path.text != 0) {
        users = (char *)self->path.text - 1;
        count = *users;
        if (count == 0 || count == (char)-1) {
            CALL(Mem_Free, users);
        } else {
            *users = (char)(count - 1);
        }
    }
    self->path.text = 0;
    self->path.length = 0;
    self->path.room = 0;
    self->vtbl = ADDR(GameFile_BaseVtable);
}
