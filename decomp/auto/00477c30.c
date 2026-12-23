#include "../decomp.h"

/* releases a reference to a shared object; last owner of a self-referencing wrapper deletes it */
typedef struct SharedRef SharedRef;
struct SharedRef {
    void *vtbl;         /* 0x00 */
    uint32_t obj;       /* 0x04  pointer to shared object */
    SharedRef *next;    /* 0x08 */
    SharedRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 && offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x477c30, THISCALL, void, SharedRef_Release_477c30, (SharedRef *self)) {
    SharedRef *next = self->next;
    if (next == NULL) {
        self->obj = 0;
        return;
    }
    if (next == self) {
        uint32_t obj = self->obj;
        if (obj != 0) {
            uint32_t ref = *(uint32_t *)(obj + 4);
            if (ref != 0) {
                uint8_t *rc = (uint8_t *)(ref - 1);
                uint8_t c = *rc;
                if (c == 0 || c == 0xff) {
                    CALL_CDECL(0x54a2d0, rc);
                } else {
                    *rc = (uint8_t)(c - 1);
                }
            }
            *(uint32_t *)(obj + 4) = 0;
            *(uint32_t *)(obj + 8) = 0;
            *(uint32_t *)(obj + 0xc) = 0;
            CALL_CDECL(0x54a2d0, obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = 0;
            return;
        }
    } else {
        next->prev = self->prev;
        self->prev->next = self->next;
    }
    self->prev = NULL;
    self->next = NULL;
    self->obj = 0;
}
