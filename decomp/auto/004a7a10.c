#include "../decomp.h"

/* reinitializes an array buffer holding 4-byte elements and updates its shared-list links */
typedef struct ArrayObj ArrayObj;
struct ArrayObj {
    uint32_t reserved;   /* 0x00 */
    uint32_t data;       /* 0x04 */
    uint32_t elemSize;   /* 0x08 */
    uint32_t count;      /* 0x0c */
    ArrayObj *next;      /* 0x10 */
    ArrayObj *prev;      /* 0x14 */
};
_Static_assert(offsetof(ArrayObj, data) == 0x04 &&
               offsetof(ArrayObj, elemSize) == 0x08 &&
               offsetof(ArrayObj, count) == 0x0c &&
               offsetof(ArrayObj, next) == 0x10 &&
               offsetof(ArrayObj, prev) == 0x14, "ArrayObj");

GAME_FN(0x4a7a10, THISCALL, void, Array_Reset_4a7a10, (ArrayObj *self, uint32_t count)) {
    uint32_t raw;
    ArrayObj *oldNext;
    ArrayObj *oldPrev;

    self->prev = 0;
    self->next = 0;
    raw = CALL_CDECL(0x54a1d0, count * 4);

    oldNext = self->next;
    if (oldNext != 0) {
        if (oldNext == self) {
            CALL_CDECL(0x54a2d0, self->data);
        } else {
            oldPrev = self->prev;
            oldNext->prev = oldPrev;
            self->prev->next = self->next;
        }
        self->prev = 0;
        self->next = 0;
    }

    self->data = 0;
    self->count = 0;
    if (raw != 0) {
        self->data = raw;
        self->elemSize = 4;
        self->prev = self;
        self->next = self;
        self->count = count;
    }
}
