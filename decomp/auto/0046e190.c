#include "../decomp.h"

/* In-range mouse/coordinate guard: polls the device twice, nudges a counter, then refreshes via ScrollBar_Update */
typedef struct Obj46e190 {
    uint8_t pad_00[0x3c];        /* 0x00 */
    uint8_t flag_3c;             /* 0x3c */
    uint8_t pad_3d[0x54 - 0x3d]; /* 0x3d */
    int32_t field_54;            /* 0x54 */
    int32_t field_58;            /* 0x58 */
    int32_t field_5c;            /* 0x5c */
} Obj46e190;
_Static_assert(offsetof(Obj46e190, flag_3c) == 0x3c &&
               offsetof(Obj46e190, field_54) == 0x54 &&
               offsetof(Obj46e190, field_58) == 0x58 &&
               offsetof(Obj46e190, field_5c) == 0x5c, "Obj46e190");

GAME_FN(0x46e190, THISCALL, uint32_t, TrunkBar_HandleWheel, (Obj46e190 *self)) {
    uint8_t *base;
    uint8_t *frame;
    uint32_t obj;
    uint32_t *vt;
    int32_t a, b, r;

    if (DeckTable_CardsMoving != 0)
        return 0;
    base = (uint8_t *)(uint32_t)DeckTable_Current;
    if (*(uint32_t *)(base + 0x1ac) != 0)
        return 0;
    if (*(uint32_t *)(base + 0xbf4) != 0)
        return 0;

    frame = (uint8_t *)guest_frame();
    obj = (uint32_t)Mouse_Object;
    vt = *(uint32_t **)obj;
    CALL_THIS(vt[1], (void *)obj, (void *)(frame + 4), (void *)(frame + 8));

    a = *(int32_t *)(frame + 4);
    b = *(int32_t *)(frame + 8);
    if (a > 0xde && a < 0x307 && b > 0x32 && b < 0x22d) {
        obj = (uint32_t)Mouse_Object;
        vt = *(uint32_t **)obj;
        r = (int32_t)CALL_THIS(vt[0x11], (void *)obj);
        if (r < 0) {
            if (self->flag_3c != 0) {
                int32_t v = self->field_54;
                uint32_t d = (v < self->field_5c) ? 1u : 0u;
                self->field_54 = (int32_t)((uint32_t)v + d);
            }
        } else if (r > 0) {
            if (self->flag_3c != 0) {
                int32_t v = self->field_54;
                uint32_t d = (v > self->field_58) ? 1u : 0u;
                self->field_54 = (int32_t)((uint32_t)v - d);
                CALL(ScrollBar_Update, self);
                return 0;
            }
        }
    }
    CALL(ScrollBar_Update, self);
    return 0;
}
