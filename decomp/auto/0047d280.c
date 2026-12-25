#include "../decomp.h"

/* Clears the indexed table entry and invokes the argument object's slot callback */
GAME_FN(0x47d280, THISCALL, uint32_t, AlbumCardInfo_DrawCard, (uint8_t *self, uint8_t *arg))
{
    uint8_t *base = self + 0x1e0;
    uint32_t local = 0;

    uint8_t *obj = *(uint8_t **)(base + 0x50);
    CALL_THIS((*(uint32_t **)obj)[0], obj, &local);
    CALL_THIS((*(uint32_t **)base)[2], base, local, 0xffffffffu);

    (*(uint32_t **)(base + 0x28))[local] = 0;
    uint32_t elem = *(uint32_t *)(*(uint8_t **)(base + 0x60) + local * 8 + 4);
    return CALL_THIS((*(uint32_t **)arg)[3], arg, elem, 0, 0, 0, 0, 0);
}
