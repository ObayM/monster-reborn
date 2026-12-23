#include "../decomp.h"

/* Constructor for the card-list manager: runs the base constructor, lazily creates and
   registers the two list objects from their path files, then initializes manager fields. */
GAME_FN(0x450730, THISCALL, uint32_t, CardListMgr_Ctor_450730, (uint8_t *self, uint32_t param_2))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *strtmp = frame - 0x10;
    uint32_t old, obj1, obj2;

    /* base-constructor descriptor and spilled self */
    FIELD(uint32_t, frame, 0x14) = (uint32_t)(uintptr_t)self;
    FIELD(uint16_t, frame, 0x12) = 0x8016;
    CALL_THIS(0x450260, self, param_2, (uint32_t)(uintptr_t)(frame + 0x12));

    FIELD(uint32_t, self, 0x130) = 0x5da888;

    old = GAME_VAR(uint32_t, 0x5f2ff0);
    GAME_VAR(uint32_t, 0x5f2ff0) = old + 1;

    if (old == 0) {
        uint32_t o, vt, fn;
        uint32_t s0, s1, s2, s3;

        obj1 = CALL_CDECL(0x54a1d0, 0x8c);
        if (obj1 != 0) {
            uint8_t *p = (uint8_t *)(uintptr_t)obj1;
            CALL_THIS(0x413890, p);
            CALL_THIS(0x486050, p + 0x7c,
                      (uint32_t)(uintptr_t)(frame + 0x2c));
            FIELD(uint32_t, p, 0) = 0x5da45c;
        }
        GAME_VAR(uint32_t, 0x5f2ff8) = obj1;

        obj2 = CALL_CDECL(0x54a1d0, 0x8c);
        if (obj2 != 0) {
            uint8_t *p = (uint8_t *)(uintptr_t)obj2;
            CALL_THIS(0x413890, p);
            CALL_THIS(0x486050, p + 0x7c,
                      (uint32_t)(uintptr_t)(frame + 0x0f));
            FIELD(uint32_t, p, 0) = 0x5da45c;
        }
        GAME_VAR(uint32_t, 0x5f2ff4) = obj2;

        /* first list: "Mege/card/list_card.txt" */
        CALL_THIS(0x40e960, strtmp, 0x5eb89c,
                  (uint32_t)(uintptr_t)(frame + 0x10));
        s0 = FIELD(uint32_t, strtmp, 0);
        s1 = FIELD(uint32_t, strtmp, 4);
        s2 = FIELD(uint32_t, strtmp, 8);
        s3 = FIELD(uint32_t, strtmp, 12);
        o = GAME_VAR(uint32_t, 0x5f2ff8);
        vt = FIELD(uint32_t, (uint8_t *)(uintptr_t)o, 0);
        fn = FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, 0);
        CALL_THIS(fn, o, s0, s1, s2, s3);

        /* second list: "Mege/mini/list_card.txt" */
        CALL_THIS(0x40e960, strtmp, 0x5eb884,
                  (uint32_t)(uintptr_t)(frame + 0x11));
        s0 = FIELD(uint32_t, strtmp, 0);
        s1 = FIELD(uint32_t, strtmp, 4);
        s2 = FIELD(uint32_t, strtmp, 8);
        s3 = FIELD(uint32_t, strtmp, 12);
        o = GAME_VAR(uint32_t, 0x5f2ff4);
        vt = FIELD(uint32_t, (uint8_t *)(uintptr_t)o, 0);
        fn = FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, 0);
        CALL_THIS(fn, o, s0, s1, s2, s3);

        /* register both list objects with the global containers */
        o = CALL_THIS(0x417f40, (uint32_t)GAME_VAR(uint32_t, 0x5f2ff8), 0);
        vt = FIELD(uint32_t, (uint8_t *)(uintptr_t)o, 0);
        fn = FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, 0x38);
        CALL_THIS(fn, o, 0x5f2ffc, 0x5f3000);

        o = CALL_THIS(0x417f40, (uint32_t)GAME_VAR(uint32_t, 0x5f2ff4), 0);
        vt = FIELD(uint32_t, (uint8_t *)(uintptr_t)o, 0);
        fn = FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, 0x38);
        CALL_THIS(fn, o, 0x5f3004, 0x5f3008);
    }

    FIELD(uint32_t, self, 0) = 0x5db304;
    FIELD(uint32_t, self, 0x14) = GAME_VAR(uint32_t, 0x5db570);
    FIELD(uint32_t, self, 0x18) = 0x12c;
    FIELD(uint32_t, self, 0xc) = 0x110;
    FIELD(uint32_t, self, 0x10) = 0xffffff80U;
    FIELD(uint32_t, self, 0x12c) = param_2;

    return (uint32_t)(uintptr_t)self;
}
