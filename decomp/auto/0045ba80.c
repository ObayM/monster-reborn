#include "../decomp.h"

/* Releases the shared reference held by this object and resets its vtables */
typedef struct SharedRef_45ba80 SharedRef_45ba80;
struct SharedRef_45ba80 {
    uint32_t vtbl;              /* 0x00 */
    uint32_t obj;               /* 0x04 */
    SharedRef_45ba80 *next;     /* 0x08 */
    SharedRef_45ba80 *prev;     /* 0x0c */
};
_Static_assert(offsetof(SharedRef_45ba80, vtbl) == 0x00 &&
               offsetof(SharedRef_45ba80, obj) == 0x04 &&
               offsetof(SharedRef_45ba80, next) == 0x08 &&
               offsetof(SharedRef_45ba80, prev) == 0x0c,
               "SharedRef_45ba80");

GAME_FN(0x45ba80, THISCALL, uint32_t, SharedRef_DestructTextPicture, (SharedRef_45ba80 *self)) {
    uint32_t eax;

    self->vtbl = ADDR(SharedRef_TextPictureVtable);
    eax = (uint32_t)self->next;

    if (self->next != NULL) {
        if (self->next == self) {
            uint32_t obj = self->obj;
            if (obj != NULL) {
                uint32_t *vtbl = *(uint32_t **)obj;
                eax = (uint32_t)CALL_THIS(vtbl[1], (void *)obj, 1);
            } else {
                eax = (uint32_t)self;
            }
        } else {
            SharedRef_45ba80 *next = self->next;
            next->prev = self->prev;

            SharedRef_45ba80 *prev = self->prev;
            SharedRef_45ba80 *next_reloaded = self->next;
            prev->next = next_reloaded;
            eax = (uint32_t)next_reloaded;
        }
        self->prev = NULL;
        self->next = NULL;
    }

    self->obj = 0;
    self->vtbl = ADDR(SharedRef_BaseVtable);
    return eax;
}
