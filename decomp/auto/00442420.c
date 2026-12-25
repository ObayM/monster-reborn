#include "../decomp.h"

static uint32_t Rd32_442420(uint32_t addr) { return *(uint32_t *)addr; }
static void Wr32_442420(uint32_t addr, uint32_t val) { *(uint32_t *)addr = val; }
static uint8_t Rd8_442420(uint32_t addr) { return *(uint8_t *)addr; }
static uint32_t Vfn_442420(uint32_t obj, uint32_t off) {
    return Rd32_442420(Rd32_442420(obj) + off);
}

/* Updates the 20-cell grid and forwards the resulting geometry to the target object. */
GAME_FN(0x442420, THISCALL, uint32_t, TypeDialog_Draw, (uint32_t self, uint32_t child)) {
    uint32_t gf = (uint32_t)guest_frame();

    CALL(Dialog_Draw, self, child);

    uint32_t cond = Rd32_442420(self + 0x14);
    if (cond != 0) {
        return cond;
    }

    uint32_t esi = self + 0xe8;

    uint32_t obj138 = Rd32_442420(self + 0x138);
    Wr32_442420(gf + 0x10, 1);
    CALL_THIS(Vfn_442420(obj138, 0), obj138, gf + 0x10);

    uint32_t idx = Rd32_442420(gf + 0x10);
    CALL_THIS(Vfn_442420(esi, 8), esi, idx, 0xffffffffu);

    uint32_t clear_base = Rd32_442420(esi + 0x28);
    uint32_t idx2 = Rd32_442420(gf + 0x10);
    Wr32_442420(clear_base + idx2 * 4, 0);

    uint32_t arr = Rd32_442420(esi + 0x60);
    uint32_t idx3 = Rd32_442420(gf + 0x10);
    uint32_t obj = Rd32_442420(arr + idx3 * 8 + 4);
    CALL_THIS(Vfn_442420(obj, 0x38), obj, gf + 0x48, gf + 0x14);

    int32_t num = (int32_t)Rd32_442420(gf + 0x48);
    uint32_t divobj = Rd32_442420(self + 0xf0);
    int32_t den = (int32_t)Rd32_442420(divobj + 0xc);
    int32_t quotient = num / den;
    Wr32_442420(gf + 0x48, (uint32_t)quotient);

    int32_t i = 0;
    for (;;) {
        uint32_t gridret = CALL(TypeDialog_GetCellPos, self, gf + 0x2c, (uint32_t)i);

        uint32_t p0 = Rd32_442420(gridret);
        Wr32_442420(gf + 0x1c, p0);

        uint32_t p1 = Rd32_442420(gridret + 4);
        uint32_t qval = Rd32_442420(gf + 0x48);

        uint32_t iq = (uint32_t)i * qval;
        Wr32_442420(gf + 0x34, iq);

        uint32_t next_i = (uint32_t)i + 1;
        Wr32_442420(gf + 0x18, next_i);

        uint32_t next_iq = next_i * qval;
        Wr32_442420(gf + 0x3c, next_iq);

        uint32_t base = Rd32_442420(gf + 0x14);
        Wr32_442420(gf + 0x20, p1);

        uint32_t twoq = qval + qval;
        uint32_t twobase = base + base;
        Wr32_442420(gf + 0x38, 0);
        Wr32_442420(gf + 0x28, twobase);

        uint32_t selected = Rd32_442420(self + 0x188);
        int is_selected = ((uint32_t)i == selected);
        Wr32_442420(gf + 0x40, base);
        Wr32_442420(gf + 0x24, twoq);

        int branch_a = 0;
        if (is_selected) {
            if ((Rd8_442420(self + 0x190) & 2) == 0) {
                branch_a = 1;
            }
        }

        uint32_t obj138b = Rd32_442420(esi + 0x50);
        Wr32_442420(gf + 0x10, 1);
        CALL_THIS(Vfn_442420(obj138b, 0), obj138b, gf + 0x10);

        uint32_t idxb = Rd32_442420(gf + 0x10);
        CALL_THIS(Vfn_442420(esi, 8), esi, idxb, 0xffffffffu);

        uint32_t clear_b = Rd32_442420(esi + 0x28);
        uint32_t idxc = Rd32_442420(gf + 0x10);
        Wr32_442420(clear_b + idxc * 4, 0);

        uint32_t v20 = Rd32_442420(gf + 0x20);
        uint32_t v1c = Rd32_442420(gf + 0x1c);
        uint32_t p2vt = Rd32_442420(child);
        uint32_t arr_b = Rd32_442420(esi + 0x60);
        uint32_t idxd = Rd32_442420(gf + 0x10);
        uint32_t obj_b = Rd32_442420(arr_b + idxd * 8 + 4);

        if (branch_a) {
            CALL_THIS(Rd32_442420(p2vt + 0x4c), child, obj_b, v1c, v20,
                      gf + 0x34, gf + 0x24, 0);
        } else {
            CALL_THIS(Rd32_442420(p2vt + 0x48), child, obj_b, v1c, v20,
                      0x80, gf + 0x34, gf + 0x24, 0);
        }

        i = (int32_t)Rd32_442420(gf + 0x18);
        if (!(i < 0x14)) {
            break;
        }
    }

    uint32_t selected_final = Rd32_442420(self + 0x188);
    if ((int32_t)selected_final < 0) {
        return selected_final;
    }

    uint32_t obj174 = self + 0x174;
    uint32_t retobj = CALL_THIS(Vfn_442420(obj174, 8), obj174);
    CALL_THIS(Vfn_442420(retobj, 0x38), retobj, gf + 0x48, gf + 0x14);

    uint32_t ybase = Rd32_442420(self + 0x20) + 0x28;
    uint32_t v48 = Rd32_442420(gf + 0x48);
    uint32_t xbase = Rd32_442420(self + 0x1c);
    uint32_t p2vt_final = Rd32_442420(child);

    int32_t half = (int32_t)v48 / 2;
    uint32_t x = xbase - (uint32_t)half;

    uint32_t ret2 = CALL_THIS(Vfn_442420(obj174, 8), obj174);
    uint32_t ret3 = CALL_THIS(Rd32_442420(p2vt_final + 0x4c), child, ret2, x, ybase, 0, 0, 0);
    return ret3;
}
