#include "../decomp.h"

/* replaces the list head with head->next and returns the old head through an out pointer */
GAME_FN(0x4443f0, THISCALL, uint32_t, List_PopHead_4443f0, (uint32_t *self, uint32_t *out, uint32_t unused))
{
    uint32_t *node = (uint32_t *)*self;   /* edx = [ecx] */
    *self = *node;                        /* [ecx] = [edx] */
    *out = (uint32_t)node;                /* [out] = edx */
    return (uint32_t)out;                 /* eax still holds the out pointer */
}
