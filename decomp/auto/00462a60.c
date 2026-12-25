#include "../decomp.h"

typedef struct GameActor GameActor;
struct GameActor {
    uint8_t pad00[0x38];
    uint32_t *array38; /* 0x38 */
    uint8_t pad3c[0x24];
    uint8_t *obj60; /* 0x60 */
    uint8_t pad64[0x0c];
    uint8_t *table70; /* 0x70 */
    uint8_t pad74[0x2c];
    uint32_t x_a0; /* 0xa0 */
    uint32_t y_a4; /* 0xa4 */
    uint8_t padA8[0x14];
    int32_t mode_bc; /* 0xbc */
    uint8_t padC0[0x04];
    uint32_t case_c4; /* 0xc4 */
};
_Static_assert(
    offsetof(GameActor, array38) == 0x38 &&
    offsetof(GameActor, obj60) == 0x60 &&
    offsetof(GameActor, table70) == 0x70 &&
    offsetof(GameActor, x_a0) == 0xa0 &&
    offsetof(GameActor, y_a4) == 0xa4 &&
    offsetof(GameActor, mode_bc) == 0xbc &&
    offsetof(GameActor, case_c4) == 0xc4,
    "GameActor");

static uint32_t VtblFn_462a60(uint32_t obj, uint32_t off)
{
    uint8_t *vt = *(uint8_t **)obj;
    return *(uint32_t *)(vt + off);
}

/* performs mode-dependent actor teardown and dispatches the final update by case */
GAME_FN(0x462a60, THISCALL, void, SortPanel_Draw, (GameActor *self, uint32_t arg))
{
    uint8_t *frame;
    uint32_t idx;
    uint32_t obj;
    uint32_t sel;
    uint32_t c;
    int32_t count;

    if (self->mode_bc == 2) {
        return;
    }

    frame = (uint8_t *)guest_frame();

    CALL(Panel_GetOpeningRect, self,
              (uint32_t)(frame + 0x18),
              (uint32_t)(frame + 0x28),
              (uint32_t)(frame + 0x20),
              (uint32_t)(frame + 0x14));

    *(uint32_t *)(frame + 0x10) = (uint32_t)self->mode_bc;
    obj = (uint32_t)self->obj60;
    CALL_THIS(VtblFn_462a60(obj, 0), (void *)obj, (uint32_t)(frame + 0x10));

    idx = *(uint32_t *)(frame + 0x10);
    CALL_THIS(VtblFn_462a60((uint32_t)((uint8_t *)self + 0x10), 8),
              (void *)((uint8_t *)self + 0x10), idx, 0xffffffffU);

    idx = *(uint32_t *)(frame + 0x10);
    self->array38[idx] = 0;

    sel = *(uint32_t *)(self->table70 + idx * 8 + 4);
    CALL_THIS(VtblFn_462a60(sel, 0x70), (void *)sel, 0xbff00U);

    c = self->case_c4;
    if (c == 1 || c == 3 || c == 5) {
        *(uint32_t *)(frame + 0x10) = (uint32_t)self->mode_bc;
        obj = (uint32_t)self->obj60;
        CALL_THIS(VtblFn_462a60(obj, 0), (void *)obj, (uint32_t)(frame + 0x10));

        idx = *(uint32_t *)(frame + 0x10);
        CALL_THIS(VtblFn_462a60((uint32_t)((uint8_t *)self + 0x10), 8),
                  (void *)((uint8_t *)self + 0x10), idx, 0xffffffffU);

        idx = *(uint32_t *)(frame + 0x10);
        self->array38[idx] = 0;

        sel = *(uint32_t *)(self->table70 + idx * 8 + 4);
        {
            uint32_t v14 = *(uint32_t *)(frame + 0x14);
            uint32_t v18 = *(uint32_t *)(frame + 0x18);
            uint32_t v1c = *(uint32_t *)(frame + 0x1c);
            uint32_t x = self->x_a0 + v18;
            uint32_t y = self->y_a4 + v1c;

            CALL_THIS(VtblFn_462a60(arg, 0x10), (void *)arg,
                      sel, x, y, v14,
                      (uint32_t)(frame + 0x28),
                      (uint32_t)(frame + 0x20),
                      0U);
        }
    }
    else if (c == 2) {
        *(uint32_t *)(frame + 0x10) = (uint32_t)self->mode_bc;
        obj = (uint32_t)self->obj60;
        CALL_THIS(VtblFn_462a60(obj, 0), (void *)obj, (uint32_t)(frame + 0x10));

        idx = *(uint32_t *)(frame + 0x10);
        CALL_THIS(VtblFn_462a60((uint32_t)((uint8_t *)self + 0x10), 8),
                  (void *)((uint8_t *)self + 0x10), idx, 0xffffffffU);

        idx = *(uint32_t *)(frame + 0x10);
        self->array38[idx] = 0;

        sel = *(uint32_t *)(self->table70 + idx * 8 + 4);
        CALL_THIS(VtblFn_462a60(arg, 8), (void *)arg,
                  sel, self->x_a0, self->y_a4, 0U, 0U, 0U);

        count = GAME_VAR(int32_t, ADDR(SortPanel_ButtonCounts) + (uint32_t)self->mode_bc * 4U);
        if (count > 0) {
            uint32_t i = 0;
            uint32_t cur = (uint32_t)((uint8_t *)self + 0xf0);

            do {
                CALL_THIS(VtblFn_462a60(cur, 0x0c), (void *)cur, arg);
                {
                    uint32_t m = (uint32_t)self->mode_bc;
                    i++;
                    cur += 0xc8;
                    if ((int32_t)i >= GAME_VAR(int32_t, ADDR(SortPanel_ButtonCounts) + m * 4U)) {
                        break;
                    }
                }
            } while (1);
        }
    }
}
