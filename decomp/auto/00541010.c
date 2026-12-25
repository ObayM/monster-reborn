#include "../decomp.h"

typedef struct Obj541010 Obj541010;
struct Obj541010 {
    uint32_t *vtbl;        /* 0x00 */
    uint32_t  f04;         /* 0x04 */
    uint32_t  field8;      /* 0x08 */
    uint32_t  f0c;         /* 0x0c */
    uint32_t  f10;         /* 0x10 */
    uint8_t   str14[0x10]; /* 0x14 */
    uint8_t   b24;         /* 0x24 */
    uint8_t   b25;         /* 0x25 */
    uint8_t   b26;         /* 0x26 */
    uint8_t   b27;         /* 0x27 */
};
_Static_assert(offsetof(Obj541010, field8) == 0x08, "Obj541010");
_Static_assert(offsetof(Obj541010, str14) == 0x14, "Obj541010");
_Static_assert(offsetof(Obj541010, b25) == 0x25, "Obj541010");
_Static_assert(offsetof(Obj541010, b26) == 0x26, "Obj541010");
_Static_assert(offsetof(Obj541010, b27) == 0x27, "Obj541010");

static void ReleaseStackRefString_541010(uint8_t *obj) {
    uint32_t p = FIELD(uint32_t, obj, 4);
    if (p != 0) {
        uint8_t *hdr = (uint8_t *)(uintptr_t)(p - 1);
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
}

/* validates/rebuilds a ref-counted string member depending on flags, returning status 0/1/2 */
GAME_FN(0x541010, THISCALL, uint32_t, sub_541010, (Obj541010 *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    if (self->field8 == 0) {
        return 1;
    }

    if (self->b26 == 0 && self->b27 == 0) {
        uint8_t *objA = frame + 0x1c;
        uint8_t al = ORIG_STACK(uint8_t, 0xb);
        objA[0] = al;
        FIELD(uint32_t, objA, 4) = 0;
        FIELD(uint32_t, objA, 8) = 0;
        FIELD(uint32_t, objA, 0xc) = 0;

        CALL(String_AssignSub, objA, self->str14, 0, GAME_VAR(uint32_t, String_NoPosition));
        CALL_THIS(FIELD(uint32_t *, self, 0)[3], self);
        CALL(String_AssignSub, self->str14, objA, 0, GAME_VAR(uint32_t, String_NoPosition));

        ReleaseStackRefString_541010(objA);
        return 0;
    } else {
        uint8_t *objB = frame + 0x0c;
        uint8_t dl = ORIG_STACK(uint8_t, 0xb);
        objB[0] = dl;

        CALL(RefString_Release, objB, 0);

        if (CALL(TempName_Assign, objB) != 0) {
            CALL(RefString_Release, objB, 1);
            return 2;
        }
        if (CALL_THIS(FIELD(uint32_t *, self, 0)[0x48 / 4], self, objB) != 0) {
            CALL(RefString_Release, objB, 1);
            return 2;
        }

        CALL_THIS(FIELD(uint32_t *, self, 0)[3], self);
        self->b25 = 1;
        CALL(String_AssignSub, self->str14, objB, 0, GAME_VAR(uint32_t, String_NoPosition));

        ReleaseStackRefString_541010(objB);
        return 0;
    }
}
