#include "../types/asset_list.h"
#include "../types/image_list.h"

/* constructs a duel effect layer object and initializes its strings */
GAME_FN(0x456100, THISCALL, uint32_t, LayerLabel_Construct, (uint8_t *self)) {
    struct {
        String prefix;
        String file;
    } names;
    uint8_t allocs[2];
    uint32_t path[4];       /* the two joined, passed on to the loader by value */
    CALL(ScreenObject_Construct, self, 4);

    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;

    CALL(AssetList_Construct, self + 0x18);

    uint8_t alloc_byte = ORIG_STACK(uint8_t, 0x12);
    allocs[0] = alloc_byte;
    allocs[1] = ORIG_STACK(uint8_t, 0x13);

    /* empty the layout's picture vector, its load options and its name */
    Layout *layout = (Layout *)(self + 0x18);
    layout->list.images.alloc = alloc_byte;
    layout->list.images.first = NULL;
    layout->list.images.last = NULL;
    layout->list.images.end = NULL;
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    layout->name.alloc = alloc_byte;
    String_Reset(&layout->name);
    layout->list.vtbl = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0) = ADDR(LayerLabel_Vtable);

    uint32_t file = CALL(String_Construct, &names.file, STR(0x5ebdf8, "duel/effect/layerfont.txt"), &allocs[0]);
    uint32_t prefix = CALL(String_Construct, &names.prefix, STR(0x5eb5e0, "Mege/y/"), &allocs[1]);

    CALL(String_Concat, path, prefix, file);

    {
        uint32_t load = FIELD(uint32_t, layout->list.vtbl, ASSETLIST_LOAD_FROM_FILE);
        uint32_t path0 = path[0];
        uint32_t path1 = path[1];
        uint32_t path2 = path[2];
        uint32_t path3 = path[3];
        CALL_THIS(load, &layout->list, path0, path1, path2, path3);
    }

    CALL(String_Tidy, &names.prefix, 1);

    uint32_t text = (uint32_t)names.file.text;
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
