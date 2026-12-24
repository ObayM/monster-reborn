#include "../decomp.h"

/* Consumes tokens from the stream at self-0x3c4, dispatching each through a virtual handler,
   updating self->8 and self->0xc, and preserving the original EAX result on all paths. */
GAME_FN(0x47bdb0, THISCALL, uint32_t, sub_47bdb0, (uint8_t *self, uint32_t param_2))
{
    uint32_t eax = param_2;
    uint32_t count = param_2 * 4u;
    uint8_t *slot = (uint8_t *)guest_frame() + 0x10;
    uint8_t flag = *(uint8_t *)(self + 0xc);

    eax = (eax & 0xFFFFFF00u) | (uint32_t)flag;
    if (flag == 0)
        return eax;
    if (count == 0)
        return eax;

    uint8_t *base = (uint8_t *)((uint32_t)self - 0x3c4u);

    do {
        eax = CALL_THIS(0x5641f0, base, slot);
        if (eax != 1) {
            if (eax != 0) {
                *(uint8_t *)(self + 0xc) = 0;
                return eax;
            }
            {
                uint32_t p8 = *(uint32_t *)(self + 8);
                uint32_t vtbl = *(uint32_t *)base;
                uint32_t arg3 = *(uint32_t *)(p8 + 4u);
                uint32_t arg2 = *(uint32_t *)slot;
                uint32_t arg1 = *(uint32_t *)(self + 4u);
                uint32_t fn = *(uint32_t *)(vtbl + 0x14u);

                eax = CALL_THIS(fn, base, arg1, arg2, arg3);

                uint32_t new8 = *(uint32_t *)(self + 8) + 8u;
                --count;
                *(uint32_t *)(self + 8) = new8;
            }
        }
    } while (count != 0);

    return eax;
}
