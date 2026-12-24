#include "../decomp.h"

/* Picks two UI entry indices, computes their geometry, and issues draw callbacks through arg's vtable */
GAME_FN(0x441000, THISCALL, void, sub_441000_441000, (uint8_t *self, uint8_t *arg)) {
    int32_t idx = 0;    /* esp0+0x10 */
    int32_t q = 0;      /* esp0+0x0c */
    int32_t h = 0;      /* esp0+0x14 */
    int32_t j = 0;      /* esp0+0x18 */
    int32_t rect[4];    /* esp0+0x20 .. esp0+0x2c */
    int32_t i = 0;
    int32_t k;
    int special;
    int32_t x;
    int32_t y;
    uint32_t obj;
    uint32_t *vt;
    uint32_t *vtarg;

    CALL_THIS(0x488100, self, arg);

    if (*(uint32_t *)(self + 0x14) != 0)
        return;

    idx = 0;
    {
        uint32_t p = *(uint32_t *)(self + 0x138);
        vt = (uint32_t *)*(uint32_t *)p;
        CALL_THIS(vt[0], p, &idx);
    }
    vt = (uint32_t *)*(uint32_t *)(self + 0xe8);
    CALL_THIS(vt[2], self + 0xe8, idx, 0xffffffffu);
    *(uint32_t *)(*(uint32_t *)(self + 0x110) + (uint32_t)idx * 4u) = 0;

    obj = *(uint32_t *)(*(uint32_t *)(self + 0x148) + (uint32_t)idx * 8u + 4u);
    vt = (uint32_t *)*(uint32_t *)obj;
    CALL_THIS(vt[0x38 / 4], obj, &q, &h);

    q = q / *(int32_t *)(*(uint32_t *)(self + 0xf0) + 4);

    j = 0;
    i = 0;
    do {
        k = (j != 0) ? 13 : 6;
        rect[0] = (int32_t)((uint32_t)k * (uint32_t)q);
        rect[1] = 0;
        rect[2] = (int32_t)((uint32_t)(k + 1) * (uint32_t)q);
        rect[3] = h;

        special = (j == *(int32_t *)(self + 0x174)) && ((*(uint8_t *)(self + 0x178) & 2) == 0);

        idx = 0;
        {
            uint32_t p = *(uint32_t *)(self + 0x138);
            vt = (uint32_t *)*(uint32_t *)p;
            CALL_THIS(vt[0], p, &idx);
        }
        vt = (uint32_t *)*(uint32_t *)(self + 0xe8);
        CALL_THIS(vt[2], self + 0xe8, idx, 0xffffffffu);
        *(uint32_t *)(*(uint32_t *)(self + 0x110) + (uint32_t)idx * 4u) = 0;

        y = (int32_t)((uint32_t)(*(int32_t *)(self + 0x30) / 2) - (uint32_t)(h / 2)
                      + (uint32_t)*(int32_t *)(self + 0x20) - 0x19u);
        x = (int32_t)((uint32_t)*(int32_t *)(self + 0x1c) - (uint32_t)(q / 2)
                      + (uint32_t)i - 0x32u);

        obj = *(uint32_t *)(*(uint32_t *)(self + 0x148) + (uint32_t)idx * 8u + 4u);
        vtarg = (uint32_t *)*(uint32_t *)arg;

        if (special)
            CALL_THIS(vtarg[0x4c / 4], arg, obj, x, y, rect, 0, 0);
        else
            CALL_THIS(vtarg[0x48 / 4], arg, obj, x, y, 0x80u, rect, 0, 0);

        i += 100;
        j += 1;
    } while (i < 200);
}
