#include "../decomp.h"

/* Advances a per-object counter, lazily initializing a shared object and clearing an entry when the counter is zero. */
GAME_FN(0x417cf0, THISCALL, uint32_t, TrialPanel_Update, (uint8_t *self)) {
    uint8_t *g = GAME_VAR(uint8_t *, ADDR(Game_Instance));
    uint8_t *sub = g + 0x38c;

    if (*(uint32_t *)(sub + 0x28) == 0) {
        uint32_t objret = CALL(Surface_MakeNew);
        uint8_t *emb = sub + 0x24;
        uint8_t *vt = *(uint8_t **)emb;
        CALL_THIS(*(uint32_t *)(vt + 4), emb);

        if (objret != 0) {
            *(uint32_t *)(emb + 4) = objret;
            *(uint8_t **)(emb + 0xc) = emb;
            *(uint8_t **)(emb + 8) = emb;
        }

        uint8_t *obj = *(uint8_t **)(sub + 0x28);
        uint8_t *ovt = *(uint8_t **)obj;
        CALL_THIS(*(uint32_t *)(ovt + 0x68), obj, 800, 600, 0);

        uint8_t *obj2 = *(uint8_t **)(sub + 0x28);
        *(uint8_t *)(obj2 + 0x7a) = 1;
    }

    uint32_t cnt = *(uint32_t *)(self + 0x10);
    uint8_t *globalObj = *(uint8_t **)(sub + 0x28);

    if (cnt == 0) {
        uint8_t *obj64 = *(uint8_t **)(self + 0x64);
        uint8_t *obj14 = self + 0x14;
        uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0xc);

        *slot = 0;
        uint8_t *vt0 = *(uint8_t **)obj64;
        CALL_THIS(*(uint32_t *)vt0, obj64, slot);

        uint32_t idx = *slot;
        uint8_t *vt14 = *(uint8_t **)obj14;
        CALL_THIS(*(uint32_t *)(vt14 + 8), obj14, idx, 0xffffffffu);

        uint8_t *arr = *(uint8_t **)(obj14 + 0x28);
        uint32_t idx2 = *slot;
        *(uint32_t *)(arr + idx2 * 4) = 0;

        uint8_t *base = *(uint8_t **)(obj14 + 0x60);
        uint32_t idx3 = *slot;
        uint8_t *gvt = *(uint8_t **)globalObj;
        uint32_t arg = *(uint32_t *)(base + idx3 * 8 + 4);
        CALL_THIS(*(uint32_t *)(gvt + 0xc), globalObj, arg, 0, 0, 0, 0, 0);
    }

    uint32_t newcnt = *(uint32_t *)(self + 0x10) + 4;
    *(uint32_t *)(self + 0x10) = newcnt;
    return newcnt;
}
