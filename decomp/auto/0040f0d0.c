#include "../decomp.h"

/* transfers ownership of a resource pointer from one object to another, releasing any resource owned by the destination */
typedef struct OwnedPtr {
    uint8_t owns;       /* 0x00 */
    uint8_t pad[3];
    void *ptr;          /* 0x04 */
} OwnedPtr;
_Static_assert(offsetof(OwnedPtr, ptr) == 4, "OwnedPtr");

GAME_FN(0x40f0d0, THISCALL, OwnedPtr *, OwnedPtr_MoveAssign_40f0d0, (OwnedPtr *self, OwnedPtr *other)) {
    if (self != other) {
        void *old = self->ptr;
        if (old != other->ptr) {
            if (self->owns != 0 && old != NULL) {
                CALL_THIS(*(uint32_t *)(*(uint32_t *)old), old, 1);
            }
            self->owns = other->owns;
            other->owns = 0;
            self->ptr = other->ptr;
            return self;
        }
        self->owns = other->owns;
        other->owns = 0;
    }
    return self;
}
