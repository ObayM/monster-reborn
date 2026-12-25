#include "../decomp.h"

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

/* zeroes the node and leaves it alone on its ring */
GAME_FN(0x4a9a70, THISCALL, void *, ScoreArray_Construct, (ScoreArrayNode *self)) {
    self->obj = NULL;
    self->field_08 = 0;
    self->field_0c = 0;
    self->next = NULL;
    self->prev = NULL;
    self->vtbl = ADDR(ScoreArray_Vtable);
    return self;
}
