#include "../types/image_list.h"
#include "../types/screen_object.h"

/* constructs the dice-effect object, its subobjects, path strings, and state fields */
static void Call64Store_45c140(volatile uint32_t *dst, uint32_t a, uint32_t b, uint32_t c) {
    unsigned long long r = CALL64(Place_GetScreenPos, a, b, c);
    dst[0] = (uint32_t)r;
    dst[1] = (uint32_t)(r >> 32);
}

GAME_FN(0x4568c0, THISCALL, uint32_t, DiceEffect_Construct, (uint8_t *self, uint16_t *arg1, uint32_t arg2)) {
    uint8_t alloc1 = ORIG_STACK(uint8_t, 0x12);
    uint8_t alloc2 = ORIG_STACK(uint8_t, 0x13);
    Layout *layout = (Layout *)(self + 0x20);
    String path;
    String prefix;
    uint32_t joined[4];   /* the combined path, handed on as the 16 bytes of a string */

    CALL(ScreenObject_Construct, self, 1u);

    CALL(AssetList_Construct, &layout->list);
    layout->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    layout->name.alloc = (uint8_t)(uint32_t)arg1;
    CALL(String_Tidy, &layout->name, 0u);
    layout->list.vtbl = ADDR(Layout_Vtable);

    ((ScreenObject *)self)->vtbl = ADDR(DiceEffect_Vtable);

    uint32_t pathRef = CALL(String_Construct, &path, (const char *)STR(0x5ebe14, "duel/effect/dice.txt"), &alloc1);
    uint32_t prefixRef = CALL(String_Construct, &prefix, (const char *)STR(0x5eb5e0, "Mege/y/"), &alloc2);

    CALL(String_Concat, joined, prefixRef, pathRef);

    CALL_THIS(*(uint32_t *)layout->list.vtbl, layout, joined[0], joined[1], joined[2], joined[3]);

    CALL(String_Tidy, &prefix, 1u);

    uint8_t *text = path.text;
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }

    FIELD(uint32_t, self, 0x0c) = 0x110u;
    FIELD(uint32_t, self, 0x10) = 0xffffff00u;

    uint16_t select = *arg1;
    uint32_t player = select & 1u;
    uint32_t place = (select >> 1) & 0x1fu;
    uint32_t card = (select >> 6) & 0xffu;
    Call64Store_45c140((volatile uint32_t *)(self + 0x18), player, place, card);
    FIELD(uint32_t, self, 0x14) = arg2;

    return (uint32_t)self;
}
