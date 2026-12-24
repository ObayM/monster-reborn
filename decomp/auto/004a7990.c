#include "../decomp.h"

/* initializes a counted reference buffer backed by a pool allocation */
typedef struct RefBuf RefBuf;
struct RefBuf {
    uint32_t unknown_00; /* 0x00 */
    uint32_t data;       /* 0x04 */
    uint32_t stride;     /* 0x08 */
    uint32_t count;      /* 0x0c */
    RefBuf *next;        /* 0x10 */
    RefBuf *prev;        /* 0x14 */
};
_Static_assert(offsetof(RefBuf, data) == 0x04 &&
               offsetof(RefBuf, stride) == 0x08 &&
               offsetof(RefBuf, count) == 0x0c &&
               offsetof(RefBuf, next) == 0x10 &&
               offsetof(RefBuf, prev) == 0x14, "RefBuf");

GAME_FN(0x4a7990, THISCALL, void, RefBuf_Init_4a7990, (RefBuf *self, uint32_t count)) {
    uint32_t data;

    self->prev = NULL;
    self->next = NULL;

    data = CALL_CDECL(0x54a1d0, count << 4);

    if (self->next != NULL) {
        if (self->next == self) {
            CALL_CDECL(0x54a2d0, self->data);
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }

    self->data = 0;
    self->count = 0;

    if (data != 0) {
        self->data = data;
        self->stride = 0x10;
        self->prev = self;
        self->next = self;
        self->count = count;
    }
}
