#include "../decomp.h"

/* updates an embedded object and dispatches game events depending on game state */
typedef struct GameObj43f630 GameObj43f630;
struct GameObj43f630 {
    uint8_t pad_00[0x10];
    uint32_t field_10;    /* 0x10 */
    uint32_t field_14;    /* 0x14 */
    uint8_t pad_18;       /* 0x18 */
    uint8_t field_19;     /* 0x19 */
    uint8_t pad_1a[2];    /* 0x1a */
    uint32_t field_1c;    /* 0x1c */
    uint32_t field_20;    /* 0x20 */
    uint8_t pad_24[0xc4]; /* 0x24 */
    uint32_t vtbl_e8;     /* 0xe8 */
    uint8_t pad_ec[0x22]; /* 0xec */
    uint8_t field_10e;    /* 0x10e */
};
_Static_assert(offsetof(GameObj43f630, field_10) == 0x10 &&
               offsetof(GameObj43f630, field_14) == 0x14 &&
               offsetof(GameObj43f630, field_19) == 0x19 &&
               offsetof(GameObj43f630, field_1c) == 0x1c &&
               offsetof(GameObj43f630, field_20) == 0x20 &&
               offsetof(GameObj43f630, vtbl_e8) == 0xe8 &&
               offsetof(GameObj43f630, field_10e) == 0x10e, "GameObj43f630");

GAME_FN(0x43f630, THISCALL, void, sub_43f630, (GameObj43f630 *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *p0 = (uint32_t *)(frame + 4);
    uint32_t *p1 = (uint32_t *)(frame + 8);
    uint32_t vt;
    uint8_t *obj;

    CALL(sub_4880e0, self);
    if (self->field_19 != 0) return;
    if (self->field_14 != 0) return;

    obj = (uint8_t *)self + 0xe8;
    vt = self->vtbl_e8;
    CALL_THIS(((uint32_t *)vt)[1], obj, self->field_1c, self->field_20);

    if ((uint8_t)CALL(Keys_IsPressed, GAME_VAR(uint32_t, Keys_Object), 3) != 0 ||
        (uint8_t)CALL(Keys_IsPressed, GAME_VAR(uint32_t, Keys_Object), 4) != 0) {
        vt = self->vtbl_e8;
        CALL_THIS(((uint32_t *)vt)[4], obj, p0, p1);
        CALL(sub_47fc80, GAME_VAR(uint32_t, Pointer_Object), self->field_20,
                  self->field_1c + *p0, *p1 + self->field_20);
        CALL(Sound_PlayMenu, 0);
    }

    if ((uint8_t)CALL(Keys_IsPressed, GAME_VAR(uint32_t, Keys_Object), 6) != 0) {
        CALL(sub_43e5e0, obj);
    }

    if (self->field_10e != 0) {
        self->field_19 = 1;
        self->field_10 = 1;
        CALL(Sound_PlayMenu, 1);
    }
}
