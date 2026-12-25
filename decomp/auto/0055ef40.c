#include "../decomp.h"

/* one node of the sound set's ring: next/prev close the circle, head points at the shared nil node */
typedef struct SoundSetNode {
    struct SoundSetNode *next;   /* 0x00 */
    struct SoundSetNode *head;   /* 0x04 */
    struct SoundSetNode *prev;   /* 0x08 */
    uint32_t field_0c;           /* 0x0c */
    uint32_t users;              /* 0x10 */
} SoundSetNode;
_Static_assert(sizeof(SoundSetNode) == 0x14, "SoundSetNode");

typedef struct SoundSet {
    uint8_t flag_b;          /* 0x00 */
    uint8_t flag_a;          /* 0x01 */
    uint8_t pad_02[2];
    SoundSetNode *node;      /* 0x04 */
    uint8_t flag_08;         /* 0x08 */
    uint8_t pad_09[3];
    uint32_t field_0c;       /* 0x0c */
} SoundSet;
_Static_assert(sizeof(SoundSet) == 0x10, "SoundSet");

/* constructor: copies two flag bytes and builds the list header, creating the shared nil node on first use */
GAME_FN(0x55ef40, THISCALL, uint8_t *, SoundSet_Construct, (uint8_t *self_, uint8_t *a, uint8_t *b)) {
    SoundSet *self = (SoundSet *)self_;
    uint32_t critsec = 0;

    self->flag_b = *b;
    self->flag_a = *a;
    self->flag_08 = 0;
    CALL(CritSec_Enter, &critsec);
    if (Sound_SetNil == 0) {
        SoundSetNode *nil = (SoundSetNode *)CALL(Mem_Alloc, 0x14);
        nil->head = NULL;
        nil->users = 1;
        Sound_SetNil = (uint32_t)(uintptr_t)nil;
        nil->next = NULL;
        GAME_VAR(uint32_t *, ADDR(Sound_SetNil))[2] = 0;
    }
    Sound_SetNilUsers++;
    SoundSetNode *head = (SoundSetNode *)(uintptr_t)Sound_SetNil;
    SoundSetNode *node = (SoundSetNode *)CALL(Mem_Alloc, 0x14);
    node->head = head;
    node->users = 0;
    self->node = node;
    self->field_0c = 0;
    node->next = node;
    node = self->node;
    node->prev = node;
    CALL_THIS(AT_CritSec_Leave, &critsec);
    return self_;
}
