#include "../decomp.h"

/* Copies a list node into self, passes a temporary node by value to a virtual handler, then cleans up. */
GAME_FN(0x494e40, THISCALL, void, MusicPlayer_SetFactory, (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4)) {
    uint32_t byval[4];
    uint8_t *frame = (uint8_t *)guest_frame();
    volatile uint32_t *param = (volatile uint32_t *)(frame + 0x20);
    volatile uint32_t *tmp = (volatile uint32_t *)((uint8_t *)byval);
    uint8_t *node = self + 0xc;

    if (node != (uint8_t *)param) {
        uint32_t vt = *(uint32_t *)node;
        CALL_THIS(*(uint32_t *)(vt + 4), node);

        if (param[2] != 0) {
            uint32_t p;
            *(uint32_t *)(node + 8) = (uint32_t)param;
            p = param[3];
            *(uint32_t *)(node + 0xc) = p;
            *(uint32_t *)((uint8_t *)p + 8) = (uint32_t)node;
            param[3] = (uint32_t)node;
        }
        *(uint32_t *)(node + 4) = param[1];
    }

    *(volatile uint32_t *)(frame + 0xc) = (uint32_t)tmp;
    tmp[0] = ADDR(SharedRef_AudioFactoryVtable);
    if (*(uint32_t *)(node + 8) != 0) {
        uint32_t p;
        tmp[2] = (uint32_t)node;
        p = *(uint32_t *)(node + 0xc);
        tmp[3] = p;
        *(uint32_t *)((uint8_t *)p + 8) = (uint32_t)tmp;
        *(uint32_t *)(node + 0xc) = (uint32_t)tmp;
    } else {
        tmp[2] = 0;
        tmp[3] = 0;
    }
    tmp[1] = *(uint32_t *)(node + 4);

    {
        uint32_t obj = CALL(SharedRef_GetObject, self + 4);
        uint32_t ovt = *(uint32_t *)obj;
        CALL_THIS(*(uint32_t *)(ovt + 0x34), (uint8_t *)obj,
                  (uint32_t)tmp[0], (uint32_t)tmp[1], (uint32_t)tmp[2], (uint32_t)tmp[3]);
    }

    param[0] = ADDR(SharedRef_AudioFactoryVtable);
    {
        uint32_t x = param[2];
        if (x != 0) {
            if (x == (uint32_t)param) {
                uint32_t obj = param[1];
                if (obj != 0) {
                    uint32_t vt = *(uint32_t *)obj;
                    CALL_THIS(*(uint32_t *)vt, (uint8_t *)obj, 1);
                }
            } else {
                uint32_t p = param[3];
                *(uint32_t *)(x + 0xc) = p;
                p = param[3];
                x = param[2];
                *(uint32_t *)(p + 8) = x;
            }
        }
    }
}
