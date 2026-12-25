#include "../decomp.h"

/* constructor: initializes the base object and, on the first live instance, creates the global deck object and loads the combined deck path */
GAME_FN(0x43d090, THISCALL, uint32_t *, BanishedPile_Construct, (uint32_t *self)) {
    uint32_t strA[4];
    uint32_t strB[4];
    uint32_t arg[4];
    uint32_t *obj;
    uint32_t r1, r2, old;

    CALL(CardView_Construct, self, 0);
    self[0x2e] = 0;
    self[0] = ADDR(Pile_Vtable);
    self[3] = 0x100;
    *(uint8_t *)(self + 1) = 0;

    old = Pile_PictureRefs;
    Pile_PictureRefs = old + 1;
    if (old == 0) {
        uint8_t *empty1 = (uint8_t *)guest_frame() + 0x12;
        uint8_t *empty2 = (uint8_t *)guest_frame() + 0x13;
        uint8_t emptyByte = ORIG_STACK(uint8_t, 0x12);

        obj = (uint32_t *)CALL(Mem_Alloc, 0x8c);
        if (obj != NULL) {
            CALL(ImageList_ConstructBase, obj);
            CALL(Vector_Construct, (uint8_t *)obj + 0x5c);
            obj[0] = ADDR(ImageList_Vtable);
            *(uint8_t *)(obj + 0x1b) = 0;
            obj[0x1e] = 0;
            obj[0x1d] = 0;
            obj[0x1c] = 0;
            *(uint8_t *)(obj + 0x1f) = emptyByte;
            CALL(String_Tidy, obj + 0x1f, 0);
            obj[0] = ADDR(Layout_Vtable);
        }
        GAME_VAR(uint32_t *, ADDR(Pile_Pictures)) = obj;

        r1 = CALL(String_Construct, strA, (const char *)STR(0x5eba20, "duel/card/deck.txt"), empty1);
        r2 = CALL(String_Construct, strB, (const char *)STR(0x5eb5e0, "Mege/y/"), empty2);
        CALL(String_Concat, arg, r2, r1);
        CALL_THIS(((uint32_t *)obj[0])[0], obj, arg[0], arg[1], arg[2], arg[3]);
        CALL(String_Tidy, strB, 1);
        CALL(String_Tidy, strA, 1);
    }

    self[0] = ADDR(BanishedPile_Vtable);
    self[3] = 0xff;
    return self;
}
