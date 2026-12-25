#include "../decomp.h"

/* same ring-sharing node as RectArray, for score arrays */
typedef struct ScoreArrayNode ScoreArrayNode;
struct ScoreArrayNode {
    uint32_t vtbl;        /* 0x00 */
    void *obj;            /* 0x04 */
    uint32_t field_08;    /* 0x08 */
    uint32_t field_0c;    /* 0x0c */
    ScoreArrayNode *next; /* 0x10 */
    ScoreArrayNode *prev; /* 0x14 */
};
_Static_assert(offsetof(ScoreArrayNode, next) == 0x10 &&
               offsetof(ScoreArrayNode, prev) == 0x14, "ScoreArrayNode");

GAME_FN(0x4a9a90, THISCALL, void, ScoreArray_Destruct, (ScoreArrayNode *self)) {
    self->vtbl = ADDR(ScoreArray_Vtable);
    if (self->next) {
        if (self->next == self) {
            CALL(Mem_Free, self->obj);
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->field_0c = 0;
    self->vtbl = ADDR(PacketBase_Vtable);
}
