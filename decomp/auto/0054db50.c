#include "../decomp.h"

/* scalar deleting destructor: destroys the object, then frees it when the flags byte has bit 0 set */
typedef struct SharedRef54 SharedRef54;

GAME_FN(0x54db50, THISCALL, SharedRef54 *, SharedRef54_DeletingDtor, (SharedRef54 *self, uint32_t flags)) {
    CALL(SharedRef_Dtor_54daa0, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
