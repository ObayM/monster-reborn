#include "../decomp.h"

/* advances a counter and refreshes several viewport/state records on the object */
GAME_FN(0x458ee0, THISCALL, void, Ending_Update, (uint8_t *self, uint8_t *arg))
{
    uint8_t *gf = (uint8_t *)guest_frame();
    int32_t counter = (int32_t)(FIELD(uint32_t, self, 0xa0) + 1u);
    FIELD(uint32_t, self, 0xa0) = (uint32_t)counter;

    FIELD(uint32_t, gf, 0x2c) = 600u;
    int32_t rem1 = (counter / 2) % 600;

    uint8_t *obj = FIELD(uint8_t *, gf, 0x64);
    uint8_t *obj_vt = FIELD(uint8_t *, obj, 0);

    FIELD(uint32_t, gf, 0x30) = 0u;
    FIELD(uint32_t, gf, 0x38) = 800u;
    FIELD(uint32_t, gf, 0x28) = 800u;
    FIELD(uint32_t, gf, 0x34) = 0u;
    FIELD(uint32_t, gf, 0x20) = 0u;
    FIELD(uint32_t, gf, 0x18) = (uint32_t)rem1;
    FIELD(uint32_t, gf, 0x3c) = (uint32_t)rem1;
    FIELD(uint32_t, gf, 0x24) = (uint32_t)rem1;

    uint32_t a1 = CALL(ImageList_Get, self + 0x10, 0u);
    uint32_t fn = FIELD(uint32_t, obj_vt, 0xc);
    CALL_THIS(fn, obj, a1, 0u, 0u, gf + 0x20, 0u, 0u);

    obj_vt = FIELD(uint8_t *, obj, 0);
    uint32_t a2 = CALL(ImageList_Get, self + 0x10, 0u);
    fn = FIELD(uint32_t, obj_vt, 0xc);
    CALL_THIS(fn, obj, a2, 0u, (uint32_t)(600 - rem1), gf + 0x30, 0u, 0u);

    FIELD(uint32_t, gf, 0x4c) = 600u;
    FIELD(uint32_t, gf, 0x64) = 1u;

    int32_t tri = (int32_t)(FIELD(uint32_t, self, 0xa0) * 3u);
    int32_t rem2 = (tri / 2) % 600;

    FIELD(uint32_t, gf, 0x58) = 800u;
    FIELD(uint32_t, gf, 0x48) = 800u;
    uint8_t *gen = FIELD(uint8_t *, self, 0x60);
    FIELD(uint32_t, gf, 0x50) = 0u;
    FIELD(uint32_t, gf, 0x54) = 0u;
    FIELD(uint32_t, gf, 0x40) = 0u;
    uint8_t *gen_vt = FIELD(uint8_t *, gen, 0);
    FIELD(uint32_t, gf, 0x5c) = (uint32_t)rem2;
    FIELD(uint32_t, gf, 0x44) = (uint32_t)rem2;
    FIELD(uint32_t, gf, 0x1c) = (uint32_t)rem2;

    fn = FIELD(uint32_t, gen_vt, 0);
    CALL_THIS(fn, gen, gf + 0x64);

    uint32_t idx = FIELD(uint32_t, gf, 0x64);
    uint8_t *self10_vt = FIELD(uint8_t *, self + 0x10, 0);
    fn = FIELD(uint32_t, self10_vt, 8);
    CALL_THIS(fn, self + 0x10, idx, 0xffffffffu);

    idx = FIELD(uint32_t, gf, 0x64);
    uint8_t *arr = FIELD(uint8_t *, self, 0x38);
    FIELD(uint32_t, arr, idx * 4u) = 0u;

    uint8_t *elem_base = FIELD(uint8_t *, self, 0x70);
    uint8_t *obj_vt2 = FIELD(uint8_t *, obj, 0);
    uint32_t elem = FIELD(uint32_t, elem_base, idx * 8u + 4u);
    fn = FIELD(uint32_t, obj_vt2, 8);
    CALL_THIS(fn, obj, elem, 0u, 0u, gf + 0x40, 0u, 0u);

    FIELD(uint32_t, gf, 0x64) = 1u;
    gen = FIELD(uint8_t *, self, 0x60);
    gen_vt = FIELD(uint8_t *, gen, 0);
    fn = FIELD(uint32_t, gen_vt, 0);
    CALL_THIS(fn, gen, gf + 0x64);

    idx = FIELD(uint32_t, gf, 0x64);
    self10_vt = FIELD(uint8_t *, self + 0x10, 0);
    fn = FIELD(uint32_t, self10_vt, 8);
    CALL_THIS(fn, self + 0x10, idx, 0xffffffffu);

    arr = FIELD(uint8_t *, self, 0x38);
    idx = FIELD(uint32_t, gf, 0x64);
    FIELD(uint32_t, arr, idx * 4u) = 0u;

    elem_base = FIELD(uint8_t *, self, 0x70);
    obj_vt2 = FIELD(uint8_t *, obj, 0);
    elem = FIELD(uint32_t, elem_base, idx * 8u + 4u);
    fn = FIELD(uint32_t, obj_vt2, 8);
    CALL_THIS(fn, obj, elem, 0u, (uint32_t)(600 - rem2), gf + 0x50, 0u, 0u);

    FIELD(int32_t, gf, 0x10) = 2;
    FIELD(int32_t, gf, 0x14) = 0;

    for (;;) {
        uint32_t off = FIELD(uint32_t, gf, 0x14);
        uint8_t *base18 = FIELD(uint8_t *, self, 0x18);
        int32_t val = FIELD(int32_t, base18, off + 0x14u);
        int32_t q = val / 1000;
        int32_t mod = val % 1000;

        FIELD(int32_t, gf, 0x18) = q;
        int32_t delta = mod - FIELD(int32_t, gf, 0x1c);

        if (delta < 0) {
            int32_t lc = FIELD(int32_t, gf, 0x10);
            gen = FIELD(uint8_t *, self, 0x60);
            FIELD(uint32_t, gf, 0x64) = (uint32_t)lc;
            gen_vt = FIELD(uint8_t *, gen, 0);
            fn = FIELD(uint32_t, gen_vt, 0);
            CALL_THIS(fn, gen, gf + 0x64);

            idx = FIELD(uint32_t, gf, 0x64);
            self10_vt = FIELD(uint8_t *, self + 0x10, 0);
            fn = FIELD(uint32_t, self10_vt, 8);
            CALL_THIS(fn, self + 0x10, idx, 0xffffffffu);

            arr = FIELD(uint8_t *, self, 0x38);
            idx = FIELD(uint32_t, gf, 0x64);
            FIELD(uint32_t, arr, idx * 4u) = 0u;

            uint32_t qv = FIELD(uint32_t, gf, 0x18);
            elem_base = FIELD(uint8_t *, self, 0x70);
            obj_vt2 = FIELD(uint8_t *, obj, 0);
            idx = FIELD(uint32_t, gf, 0x64);
            elem = FIELD(uint32_t, elem_base, idx * 8u + 4u);
            fn = FIELD(uint32_t, obj_vt2, 0x4c);
            CALL_THIS(fn, obj, elem, qv, (uint32_t)delta, 0u, 0u, 0u);

            delta += 600;
        }

        int32_t lc = FIELD(int32_t, gf, 0x10);
        gen = FIELD(uint8_t *, self, 0x60);
        FIELD(uint32_t, gf, 0x64) = (uint32_t)lc;
        gen_vt = FIELD(uint8_t *, gen, 0);
        fn = FIELD(uint32_t, gen_vt, 0);
        CALL_THIS(fn, gen, gf + 0x64);

        idx = FIELD(uint32_t, gf, 0x64);
        self10_vt = FIELD(uint8_t *, self + 0x10, 0);
        fn = FIELD(uint32_t, self10_vt, 8);
        CALL_THIS(fn, self + 0x10, idx, 0xffffffffu);

        arr = FIELD(uint8_t *, self, 0x38);
        idx = FIELD(uint32_t, gf, 0x64);
        FIELD(uint32_t, arr, idx * 4u) = 0u;

        uint32_t qv = FIELD(uint32_t, gf, 0x18);
        elem_base = FIELD(uint8_t *, self, 0x70);
        obj_vt2 = FIELD(uint8_t *, obj, 0);
        idx = FIELD(uint32_t, gf, 0x64);
        elem = FIELD(uint32_t, elem_base, idx * 8u + 4u);
        fn = FIELD(uint32_t, obj_vt2, 0x4c);
        CALL_THIS(fn, obj, elem, qv, (uint32_t)delta, 0u, 0u, 0u);

        uint32_t cur_off = FIELD(uint32_t, gf, 0x14);
        int32_t cur_cnt = FIELD(int32_t, gf, 0x10);
        FIELD(uint32_t, gf, 0x14) = cur_off + 8u;
        cur_cnt++;
        FIELD(int32_t, gf, 0x10) = cur_cnt;
        if (!((cur_cnt - 2) < 4)) {
            break;
        }
    }

    uint8_t *p0c = FIELD(uint8_t *, self, 0xc);
    uint8_t *p248 = FIELD(uint8_t *, p0c, 0x248);
    fn = FIELD(uint32_t, p248, 0x28);
    uint32_t r = CALL_THIS(fn, p0c + 0x248);
    if ((r & 0xffu) != 0u) {
        uint8_t *p04 = FIELD(uint8_t *, self, 4);
        uint8_t *vt = FIELD(uint8_t *, p04, 0);
        fn = FIELD(uint32_t, vt, 0);
        CALL_THIS(fn, p04, 2u);
    }
}
