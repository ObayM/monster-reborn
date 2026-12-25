#include "../decomp.h"

/* First instance creates the shared number font and loads "Mege/y/duel/font/number.txt". */
GAME_FN(0x4839b0, THISCALL, uint32_t, NumberFont_Construct, (uint32_t *self, uint32_t glyphs, uint32_t columns)) {
    uint32_t *pictures;
    uint32_t file_name[4];
    uint32_t prefix[4];
    uint32_t path[4];
    uint8_t file_alloc, prefix_alloc;
    uint32_t users;
    uint32_t file_text, prefix_text;

    self[0] = ADDR(NumberFont_Vtable);
    users = NumberFont_Users;
    NumberFont_Users = users + 1;
    if (users == 0) {
        pictures = (uint32_t *)CALL(Mem_Alloc, 0x8c);
        if (pictures != NULL) {
            CALL(AssetList_Construct, pictures);
            pictures[0] = ADDR(ImageList_BaseVtable);
            CALL(Vector_Construct, (uint8_t *)pictures + 0x5c);
            pictures[0] = ADDR(ImageList_Vtable);
            FIELD(uint8_t, pictures, 0x6c) = 0;
            FIELD(uint32_t, pictures, 0x78) = 0;
            FIELD(uint32_t, pictures, 0x74) = 0;
            FIELD(uint32_t, pictures, 0x70) = 0;
            FIELD(uint8_t, pictures, 0x7c) = (uint8_t)glyphs;
            CALL(String_Tidy, (uint8_t *)pictures + 0x7c, 0);
            pictures[0] = ADDR(Layout_Vtable);
        }
        GAME_VAR(uint32_t *, ADDR(NumberFont_Pictures)) = pictures;
        file_text = CALL(String_Construct, file_name, (const char *)STR(0x5eb7d4, "duel/font/number.txt"), &file_alloc);
        prefix_text = CALL(String_Construct, prefix, (const char *)STR(0x5eb5e0, "Mege/y/"), &prefix_alloc);
        CALL(String_Concat, path, prefix_text, file_text);
        CALL_THIS(((uint32_t *)pictures[0])[0], pictures, path[0], path[1], path[2], path[3]);
        CALL(String_Tidy, prefix, 1);
        if (file_name[1] != 0) {
            uint8_t *refcount = (uint8_t *)file_name[1] - 1;
            uint8_t count = *refcount;
            if (count == 0 || count == 0xff) {
                CALL(Mem_Free, refcount);
            } else {
                *refcount = (uint8_t)(count - 1);
            }
        }
    }
    self[1] = glyphs;
    self[2] = columns;
    return (uint32_t)self;
}
