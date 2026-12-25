#include "../decomp.h"

/* constructor for a game object with a nested subobject at offset 0x10 */
typedef struct Obj484720 Obj484720;
struct Obj484720 {
    uint32_t vtbl;          /* 0x00 */
    uint8_t pad04[4];       /* 0x04 */
    uint8_t flag08;         /* 0x08 */
    uint8_t pad09[3];       /* 0x09 */
    uint32_t field0c;       /* 0x0c */
    uint32_t sub_vtbl;      /* 0x10 */
    uint8_t pad14[0x58];    /* 0x14 */
    uint8_t field6c;        /* 0x6c */
    uint8_t pad6d[3];       /* 0x6d */
    uint32_t field70;       /* 0x70 */
    uint32_t field74;       /* 0x74 */
    uint32_t field78;       /* 0x78 */
    uint8_t field7c;        /* 0x7c */
    uint8_t pad7d[3];       /* 0x7d */
    uint32_t field80;       /* 0x80 */
    uint32_t field84;       /* 0x84 */
    uint32_t field88;       /* 0x88 */
    uint8_t field8c;        /* 0x8c */
    uint8_t pad8d[3];       /* 0x8d */
    uint32_t field90;       /* 0x90 */
    uint32_t field94;       /* 0x94 */
    uint32_t field98;       /* 0x98 */
};
_Static_assert(offsetof(Obj484720, vtbl) == 0x00 &&
               offsetof(Obj484720, flag08) == 0x08 &&
               offsetof(Obj484720, field0c) == 0x0c &&
               offsetof(Obj484720, sub_vtbl) == 0x10 &&
               offsetof(Obj484720, field6c) == 0x6c &&
               offsetof(Obj484720, field70) == 0x70 &&
               offsetof(Obj484720, field74) == 0x74 &&
               offsetof(Obj484720, field78) == 0x78 &&
               offsetof(Obj484720, field7c) == 0x7c &&
               offsetof(Obj484720, field80) == 0x80 &&
               offsetof(Obj484720, field84) == 0x84 &&
               offsetof(Obj484720, field88) == 0x88 &&
               offsetof(Obj484720, field8c) == 0x8c &&
               offsetof(Obj484720, field90) == 0x90 &&
               offsetof(Obj484720, field94) == 0x94 &&
               offsetof(Obj484720, field98) == 0x98,
               "Obj484720 layout");

GAME_FN(0x484720, THISCALL, Obj484720 *, EndingScreen_Construct, (Obj484720 *self)) {
    uint8_t u;

    self->flag08 = 0;
    self->field0c = 0;
    self->vtbl = ADDR(Screen_Vtable);

    CALL(AssetList_Construct, (void *)((uint8_t *)self + 0x10));

    u = ORIG_STACK(uint8_t, 0xf);
    self->field6c = u;
    self->field70 = 0;
    self->field74 = 0;
    self->field78 = 0;
    self->field7c = 0;
    self->field88 = 0;
    self->field84 = 0;
    self->field80 = 0;
    self->field8c = u;
    self->field90 = 0;
    self->field94 = 0;
    self->field98 = 0;
    self->sub_vtbl = ADDR(Layout_Vtable);
    self->vtbl = ADDR(EndingScreen_Vtable);

    return self;
}
