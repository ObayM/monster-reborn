#include "../types/bust_up.h"

/* constructor for a bust-up summon object; loads its layout and registers with global DuelTransition_Instance */
GAME_FN(0x414a20, THISCALL, uint32_t, BustUpSummon_Construct, (BustUpSummon *self, uint32_t mode)) {
    CALL(ScreenObject_Construct, self, 2);

    Layout *pictures = &self->pictures;
    self->time = 0;

    CALL(ImageList_ConstructBase, &pictures->list);
    CALL(Vector_Construct, &pictures->list.images);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;

    pictures->name.alloc = (uint8_t)mode;
    CALL(String_Tidy, &pictures->name, 0);

    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->vtbl = ADDR(BustUpSummon_Vtable);

    const char *file = (mode == 0) ? (const char *)STR(0x5eb7ec, "bust_up/summon.txt") : (const char *)STR(0x5eb800, "bust_up/summon2.txt");

    /* the allocator byte in front of each string, left over from the caller's frame */
    uint8_t alloc_path = ORIG_STACK(uint8_t, 0x12);
    uint8_t alloc_prefix = ORIG_STACK(uint8_t, 0x13);

    String path_str;
    String prefix_str;
    uint32_t full[4];
    uint8_t *path = (uint8_t *)CALL(String_Construct, &path_str, file, &alloc_path);
    uint8_t *prefix = (uint8_t *)CALL(String_Construct, &prefix_str, (const char *)STR(0x5eb5e0, "Mege/y/"), &alloc_prefix);
    CALL(String_Concat, full, prefix, path);

    uint32_t vtbl = pictures->list.vtbl;
    CALL_THIS(((uint32_t *)vtbl)[0], pictures, full[0], full[1], full[2], full[3]);

    CALL(String_Tidy, &prefix_str, 1);
    CALL(String_Tidy, &path_str, 1);

    int32_t i = 0;
    vtbl = pictures->list.vtbl;
    int32_t count = (int32_t)CALL_THIS(((uint32_t *)vtbl)[9], pictures);
    while (i < count) {
        vtbl = pictures->list.vtbl;
        CALL_THIS(((uint32_t *)vtbl)[2], pictures, i, -1);
        vtbl = pictures->list.vtbl;
        i++;
        count = (int32_t)CALL_THIS(((uint32_t *)vtbl)[9], pictures);
    }

    self->mode = mode;

    uint8_t *transition = (uint8_t *)DuelTransition_Instance;
    if (transition != 0) {
        if (FIELD(uint8_t, transition, 4) == 0) {
            FIELD(uint8_t, transition, 5) = 1;
            transition = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, transition, 8) = 6;
            transition = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, transition, 0x10) = 0x20;
            transition = (uint8_t *)DuelTransition_Instance;
        }
        if (transition != 0) {
            FIELD(uint32_t, transition, 0x28) = (uint32_t)pictures;
        }
    }

    CALL(Audio_FadeOutMusic, 0);
    CALL(Sound_Play, 0x2000000b, 0);

    return (uint32_t)self;
}
