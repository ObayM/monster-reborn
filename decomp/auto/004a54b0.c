#include "../types/file_finder.h"

/* closes find handle, file handle, and deletes owned object */
GAME_FN(0x4a54b0, THISCALL, void, FileFinder_Close, (FileFinder *self)) {
    if (self->find != 0xffffffff) {
        WIN32(FindClose, self->find);
        self->find = 0xffffffff;
    }
    if (self->archive != 0xffffffff) {
        WIN32(CloseHandle, self->archive);
        self->archive = 0xffffffff;
    }
    if (self->child != NULL) {
        DELETE_OBJECT(self->child);
        self->child = NULL;
    }
}
