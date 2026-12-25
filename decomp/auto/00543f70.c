#include "../decomp.h"

typedef struct Node_543f70 {
    uint32_t vtbl;      /* 0x00 */
    uint32_t field_04;  /* 0x04 */
    uint32_t field_08;  /* 0x08 */
    uint32_t field_0c;  /* 0x0c */
    uint32_t field_10;  /* 0x10 */
    uint32_t field_14;  /* 0x14 */
} Node_543f70;
_Static_assert(offsetof(Node_543f70, field_04) == 0x04 &&
               offsetof(Node_543f70, field_0c) == 0x0c &&
               offsetof(Node_543f70, field_10) == 0x10 &&
               offsetof(Node_543f70, field_14) == 0x14, "Node_543f70");

/* Detaches the node from its shared list and resets its fields/vtables */
GAME_FN(0x543f70, THISCALL, void, SharedBuffer_Destruct, (Node_543f70 *self)) {
    uint32_t next = self->field_10;

    self->vtbl = ADDR(SharedBuffer_Vtable);
    if (next != 0) {
        if (next == (uint32_t)self) {
            CALL(Mem_Free, self->field_04);
        } else {
            uint32_t prev = self->field_14;
            FIELD(uint32_t, next, 0x14) = prev;
            uint32_t prev2 = self->field_14;
            uint32_t next2 = self->field_10;
            FIELD(uint32_t, prev2, 0x10) = next2;
        }
        self->field_14 = 0;
        self->field_10 = 0;
    }
    self->field_04 = 0;
    self->field_0c = 0;
    self->vtbl = ADDR(PacketBase_Vtable);
}
