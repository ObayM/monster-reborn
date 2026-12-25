#include "../decomp.h"

/* Constructs the main card/list game object and initializes its subobjects and shared game resources. */
GAME_FN(0x484330, THISCALL, uint32_t *, CardListCtor_484330, (uint8_t *self)) {
    uint8_t slotD, slotE, slotF;
    union { uint32_t w[4]; uint8_t b[16]; } tmp;
    uint8_t *edi;
    uint8_t *obj1;
    uint8_t *obj2;
    uint8_t *o1;
    uint8_t *o2;
    uint8_t *p1;
    uint8_t *p2;
    uint32_t *vt;
    uint32_t old;
    uint32_t res;

    slotD = ORIG_STACK(uint8_t, 0x0d);
    slotE = ORIG_STACK(uint8_t, 0x0e);
    slotF = ORIG_STACK(uint8_t, 0x0f);

    FIELD(uint8_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x00) = 0x5db238;

    edi = self + 0x10;
    CALL(sub_417f80, edi);
    CALL(sub_44c710, edi + 0x5c);

    FIELD(uint32_t, edi, 0x00) = 0x5da4b0;
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;
    FIELD(uint8_t, edi, 0x7c) = slotD;

    CALL(RefString_Release, edi + 0x7c, 0);

    FIELD(uint32_t, edi, 0x00) = 0x5da45c;
    FIELD(uint32_t, self, 0x9c) = 0x5da888;

    old = GAME_VAR(uint32_t, 0x5f2ff0);
    GAME_VAR(uint32_t, 0x5f2ff0) = old + 1;

    if (old == 0) {
        obj1 = (uint8_t *)(uint32_t)CALL(new_54a1d0, 0x8c);
        if (obj1 != 0) {
            CALL(Ctor_413890, obj1);
            CALL(sub_486050, obj1 + 0x7c, &slotD);
            FIELD(uint32_t, obj1, 0x00) = 0x5da45c;
        }

        GAME_VAR(uint32_t, 0x5f2ff8) = (uint32_t)obj1;

        obj2 = (uint8_t *)(uint32_t)CALL(new_54a1d0, 0x8c);
        if (obj2 != 0) {
            res = CALL(sub_41ae80, obj2);
        } else {
            res = 0;
        }
        GAME_VAR(uint32_t, 0x5f2ff4) = res;

        CALL(String_Construct, tmp.b, STR(0x5eb89c, "Mege/card/list_card.txt"), &slotE);
        o1 = (uint8_t *)(uint32_t)GAME_VAR(uint32_t, 0x5f2ff8);
        vt = *(uint32_t **)o1;
        CALL_THIS(vt[0], o1, tmp.w[0], tmp.w[1], tmp.w[2], tmp.w[3]);

        CALL(String_Construct, tmp.b, STR(0x5eb884, "Mege/mini/list_card.txt"), &slotF);
        o2 = (uint8_t *)(uint32_t)GAME_VAR(uint32_t, 0x5f2ff4);
        vt = *(uint32_t **)o2;
        CALL_THIS(vt[0], o2, tmp.w[0], tmp.w[1], tmp.w[2], tmp.w[3]);

        o1 = (uint8_t *)(uint32_t)GAME_VAR(uint32_t, 0x5f2ff8);
        p1 = (uint8_t *)(uint32_t)CALL(sub_417f40, o1, 0);
        vt = *(uint32_t **)p1;
        CALL_THIS(vt[0x38 / 4], p1, 0x5f2ffc, 0x5f3000);

        o2 = (uint8_t *)(uint32_t)GAME_VAR(uint32_t, 0x5f2ff4);
        p2 = (uint8_t *)(uint32_t)CALL(sub_417f40, o2, 0);
        vt = *(uint32_t **)p2;
        CALL_THIS(vt[0x38 / 4], p2, 0x5f3004, 0x5f3008);
    }

    CALL(Deck_Ctor, self + 0xa0);
    CALL(sub_4a9cc0, self + 0x48c);
    CALL(DeckScreen_Ctor, self + 0x518);

    FIELD(uint32_t, self, 0x1118) = 0;
    FIELD(uint32_t, self, 0x1114) = STR(0x5dbc78, " bH");
    FIELD(uint32_t, self, 0x1120) = 0;
    FIELD(uint32_t, self, 0x111c) = 0;

    edi = self + 0x1124;
    CALL(SharedRefNode_Init, edi, 0, 0);
    CALL(sub_486050, edi + 0x10, &slotF);

    GAME_VAR(uint32_t, 0x5f337c) = (uint32_t)edi;

    CALL(sub_447960, self + 0x1148);

    FIELD(uint32_t, self, 0x00) = 0x5dbc80;
    return (uint32_t *)self;
}
