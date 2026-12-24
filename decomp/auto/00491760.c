#include "../decomp.h"

/* adjusts the this pointer by the word stored just before it, then tail-calls 0x491220 with the same two stack args */
GAME_FN(0x491760, THISCALL, uint32_t, sub_491760, (uint32_t self, uint32_t arg1, uint32_t arg2)) {
    uint32_t delta = *(const uint32_t *)(self - 4u);
    return CALL_THIS(0x491220, self - delta, arg1, arg2);
}
