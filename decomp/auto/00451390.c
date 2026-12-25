#include "../decomp.h"

/* Clears a refcounted buffer at +0xa0, resets the sub-object vtable at +0x20, destroys and frees the vector at +0x80, then chains the sub-object cleanups */
typedef struct Obj451390 Obj451390;
struct Obj451390 {
    uint8_t pad00[0x20];
    uint32_t vf20;      /* 0x20 */
    uint8_t pad24[0x5c];
    uint32_t vecBegin;  /* 0x80 */
    uint32_t vecEnd;    /* 0x84 */
    uint32_t vecCap;    /* 0x88 */
    uint8_t pad8c[0x14];
    uint32_t bufA0;     /* 0xa0 */
    uint32_t fieldA4;   /* 0xa4 */
    uint32_t fieldA8;   /* 0xa8 */
};
_Static_assert(offsetof(Obj451390, vf20) == 0x20 &&
               offsetof(Obj451390, vecBegin) == 0x80 &&
               offsetof(Obj451390, vecEnd) == 0x84 &&
               offsetof(Obj451390, vecCap) == 0x88 &&
               offsetof(Obj451390, bufA0) == 0xa0 &&
               offsetof(Obj451390, fieldA4) == 0xa4 &&
               offsetof(Obj451390, fieldA8) == 0xa8, "Obj451390");

GAME_FN(0x451390, THISCALL, uint32_t, ExplosionEffect_Destruct, (Obj451390 *self)) {
    uint32_t p = self->bufA0;
    if (p != 0) {
        uint8_t c = ((uint8_t *)p)[-1];
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            ((uint8_t *)p)[-1] = (uint8_t)(c - 1);
        }
    }
    self->bufA0 = 0;
    self->fieldA4 = 0;
    self->fieldA8 = 0;
    self->vf20 = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), (uint8_t *)self + 0x20, 0x7fffffff);
    {
        uint32_t start = self->vecBegin;
        uint32_t end = self->vecEnd;
        uint32_t e = start;
        if (e != end) {
            do {
                CALL(OwnedPtr_Delete, (uint8_t *)e, 0);
                e += 8;
            } while (e != end);
        }
        self->vecEnd = start;
        {
            uint32_t e2 = self->vecBegin;
            while (e2 != start) {
                CALL(OwnedPtr_Delete, (uint8_t *)e2, 0);
                e2 += 8;
            }
        }
        CALL(Mem_Free, self->vecBegin);
        self->vecBegin = 0;
        self->vecEnd = 0;
        self->vecCap = 0;
    }
    CALL(AssetList_Destruct, (uint8_t *)self + 0x20);
    return CALL(ScreenObject_Destruct, (uint32_t *)self);
}
