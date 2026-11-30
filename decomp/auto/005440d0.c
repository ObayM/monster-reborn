#include "../decomp.h"

/* move-assign for an owning pointer with an ownership flag: frees current if owned, takes src's pointer and flag, clears src's flag */
typedef struct OwnPtr {
    void *vtbl;     /* 0x00 */
    void *ptr;      /* 0x04 */
    uint8_t owned;  /* 0x08 */
} OwnPtr;
_Static_assert(offsetof(OwnPtr, ptr) == 4 && offsetof(OwnPtr, owned) == 8, "OwnPtr");

GAME_FN(0x5440d0, THISCALL, OwnPtr *, OwnPtr_MoveAssign_5440d0, (OwnPtr *self, OwnPtr *other)) {
    if (self != other) {
        if (self->ptr != NULL && self->owned != 0) {
            CALL_CDECL(0x54a2d0, self->ptr);
            self->owned = 0;
        }
        self->ptr = NULL;
        self->ptr = other->ptr;
        self->owned = other->owned;
        other->owned = 0;
    }
    return self;
}
