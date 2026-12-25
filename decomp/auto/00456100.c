#include "../types/asset_list.h"

/* constructs a duel effect layer object and initializes its strings */
GAME_FN(0x456100, THISCALL, uint32_t, LayerLabel_Construct, (uint8_t *self)) {
    uint32_t strings[8];    /* [4..7] the font list file, [0..3] the picture-name prefix */
    uint8_t allocs[2];
    uint32_t path[4];       /* the two joined, passed on to the loader by value */
    uint8_t *prefix = (uint8_t *)&strings[0];
    uint8_t *font = (uint8_t *)&strings[4];
    uint32_t font_string, prefix_string, layout_vtable, load_from_file, text;
    uint8_t alloc_byte;

    CALL(ScreenObject_Construct, self, 4);

    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;

    CALL(AssetList_Construct, (uint8_t *)self + 0x18);

    alloc_byte = ORIG_STACK(uint8_t, 0x12);
    allocs[0] = alloc_byte;
    allocs[1] = ORIG_STACK(uint8_t, 0x13);

    /* empty the layout's picture vector, its load options and its name */
    FIELD(uint8_t, self, 0x74) = alloc_byte;
    FIELD(uint32_t, self, 0x78) = 0;
    FIELD(uint32_t, self, 0x7c) = 0;
    FIELD(uint32_t, self, 0x80) = 0;
    FIELD(uint8_t, self, 0x84) = 0;
    FIELD(uint32_t, self, 0x90) = 0;
    FIELD(uint32_t, self, 0x8c) = 0;
    FIELD(uint32_t, self, 0x88) = 0;
    FIELD(uint8_t, self, 0x94) = alloc_byte;
    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, self, 0x9c) = 0;
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0x18) = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0x00) = ADDR(LayerLabel_Vtable);

    font_string = CALL(String_Construct, font, (uint8_t *)STR(0x5ebdf8, "duel/effect/layerfont.txt"), &allocs[0]);
    prefix_string = CALL(String_Construct, prefix, (uint8_t *)STR(0x5eb5e0, "Mege/y/"), &allocs[1]);

    CALL(String_Concat, (uint8_t *)path, prefix_string, font_string);

    layout_vtable = FIELD(uint32_t, self, 0x18);
    load_from_file = FIELD(uint32_t, (void *)layout_vtable, ASSETLIST_LOAD_FROM_FILE);
    {
        uint32_t path0 = path[0];
        uint32_t path1 = path[1];
        uint32_t path2 = path[2];
        uint32_t path3 = path[3];
        CALL_THIS(load_from_file, (uint8_t *)self + 0x18, path0, path1, path2, path3);
    }

    CALL(String_Tidy, prefix, 1);

    /* release the font string's text */
    text = strings[5];
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t users_count = *users;
        if (users_count == 0 || users_count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(users_count - 1);
        }
    }

    return (uint32_t)self;
}
