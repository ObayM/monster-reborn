#include "../decomp.h"

/* per-frame update and pending-state transition for the active game screen */
GAME_FN(0x4762b0, THISCALL, void, sub_4762b0, (uint8_t *self, uint8_t *arg))
{
    uint32_t out[2] = {0, 0};
    uint32_t crd[2] = {0, 0};
    uint32_t parent, obj248, vt248;
    uint32_t g;

    parent = *(uint32_t *)(self + 0x0c);
    obj248 = parent + 0x248;
    vt248 = *(uint32_t *)(uintptr_t)obj248;
    CALL_THIS(*(uint32_t *)(uintptr_t)(vt248 + 4), obj248,
              (uint32_t)(uintptr_t)&out[0], (uint32_t)(uintptr_t)&out[1]);

    g = GAME_VAR(uint32_t, 0x5f3390);
    if (*(uint32_t *)(uintptr_t)(g + 0x1ac) == 0 &&
        *(uint32_t *)(self + 0x50c) == out[0] &&
        *(uint32_t *)(self + 0x510) == out[1]) {
        uint32_t old = *(uint32_t *)(self + 0x514);
        *(uint32_t *)(self + 0x514) = old + 1;
        if (old == 3 || GAME_VAR(uint32_t, 0x5f3398) != 0) {
            int32_t r = (int32_t)CALL_THIS(0x476230, (uint32_t)(uintptr_t)self);
            if (r > 0 && r < 0x45b) {
                uint32_t g3398 = GAME_VAR(uint32_t, 0x5f3398);
                if (*(uint8_t *)(uintptr_t)(g3398 + 4) != 0) {
                    uint32_t vt;
                    if (r > 0x459) {
                        r = 0x45a;
                    }
                    vt = *(uint32_t *)(self + 0xa0);
                    CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 0x24),
                              (uint32_t)(uintptr_t)(self + 0xa0), (uint32_t)r);
                }
            }
        }
    } else {
        *(uint32_t *)(self + 0x514) = 0;
    }

    *(uint32_t *)(self + 0x50c) = out[0];
    *(uint32_t *)(self + 0x510) = out[1];

    {
        uint32_t start = *(uint32_t *)(self + 0x1138);
        if (start == 0 ||
            ((*(uint32_t *)(self + 0x113c) - start) & 0xfffffff0u) == 0) {
            uint32_t vt518 = *(uint32_t *)(self + 0x518);
            CALL_THIS(*(uint32_t *)(uintptr_t)vt518,
                      (uint32_t)(uintptr_t)(self + 0x518));
            *(uint8_t *)(self + 0x120b) = 1;
        } else {
            *(uint8_t *)(self + 0x120b) = 0;
        }
    }

    CALL_CDECL(0x45d040, 1);
    CALL_THIS(0x475fd0, (uint32_t)(uintptr_t)(self + 0x1124));

    {
        uint32_t argvt = *(uint32_t *)arg;
        uint32_t rect[4] = {0, 0, 0x1d3, 0x258};
        uint32_t o1, o2, o3, vt, v_arg2;

        o1 = CALL_THIS(0x417f40, (uint32_t)(uintptr_t)(self + 0x10), 0);
        CALL_THIS(*(uint32_t *)(uintptr_t)(argvt + 0x0c),
                  (uint32_t)(uintptr_t)arg,
                  o1, 0xd9, 0, (uint32_t)(uintptr_t)&rect[0], 0, 0);

        o2 = CALL_THIS(0x417f40, (uint32_t)(uintptr_t)(self + 0x10), 0x12);
        vt = *(uint32_t *)(uintptr_t)o2;
        CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 0x38), o2,
                  (uint32_t)(uintptr_t)&crd[0],
                  (uint32_t)(uintptr_t)&crd[1]);

        o3 = CALL_THIS(0x417f40, (uint32_t)(uintptr_t)(self + 0x10), 0x12);
        v_arg2 = *(uint32_t *)arg;
        CALL_THIS(*(uint32_t *)(uintptr_t)(v_arg2 + 0x0c),
                  (uint32_t)(uintptr_t)arg,
                  o3, (uint32_t)(800u - crd[0]), 0, 0, 0, 0);
    }

    CALL_CDECL(0x45d170, (uint32_t)(uintptr_t)arg, 1);

    if (*(uint8_t *)(self + 0x120c) != 0) {
        uint32_t g2;
        int32_t r2;

        *(uint8_t *)(self + 0x120c) = 0;
        g2 = GAME_VAR(uint32_t, 0x5f3390);
        r2 = (int32_t)CALL_THIS(0x4671b0, g2);

        if (r2 == 0) {
            uint32_t g3 = GAME_VAR(uint32_t, 0x5f3390);
            uint32_t base;
            uint32_t ob, vto, ob2, ob3, vto3;
            uint32_t base2, app, vapp, g4;

            CALL_THIS(0x467240, g3);
            base = *(uint32_t *)(self + 0x0c) + 0x38c;

            if (*(uint32_t *)(uintptr_t)(base + 0x18) == 0) {
                uint32_t res = CALL_CDECL(0x54d760);
                CALL_THIS(0x544120, base + 0x14, res);

                ob = *(uint32_t *)(uintptr_t)(base + 0x18);
                vto = *(uint32_t *)(uintptr_t)ob;
                CALL_THIS(*(uint32_t *)(uintptr_t)(vto + 0x68), ob, 800, 600, 0);

                ob2 = *(uint32_t *)(uintptr_t)(base + 0x18);
                *(uint8_t *)(uintptr_t)(ob2 + 0x7a) = 1;
            }

            ob3 = *(uint32_t *)(uintptr_t)(base + 0x18);
            vto3 = *(uint32_t *)(uintptr_t)ob3;
            CALL_THIS(*(uint32_t *)(uintptr_t)(vto3 + 0x0c), ob3,
                      (uint32_t)(uintptr_t)arg, 0, 0, 0, 0, 0);

            base2 = *(uint32_t *)(self + 0x0c) + 0x38c;
            CALL_THIS(0x55d4f0, base2, 0x13, 0x10, 0, 0x100);

            CALL_CDECL(0x44bee0, 2, 0);

            app = *(uint32_t *)(self + 4);
            vapp = *(uint32_t *)(uintptr_t)app;
            CALL_THIS(*(uint32_t *)(uintptr_t)vapp, app, 7);

            g4 = GAME_VAR(uint32_t, 0x5f2fb8);
            *(uint8_t *)(uintptr_t)(g4 + 0x389) = 1;

            CALL_CDECL(0x5c03d0, 0x10000001, 0);
            return;
        }

        CALL_THIS(0x4757c0, (uint32_t)(uintptr_t)(self + 0x1124),
                  4, 0x190, 0x12c);
        CALL_CDECL(0x5c03d0, 0x10000003, 0);
    }
}
