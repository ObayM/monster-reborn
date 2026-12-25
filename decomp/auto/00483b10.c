#include "../decomp.h"

/* constructor for a duel-effect banner (duelend.txt); builds a string via vtable[0] of its Layout sub-object at +0x18 */
GAME_FN(0x483b10, THISCALL, uint32_t, DuelEndBanner_Construct, (uint8_t *self)) {
    uint8_t name_alloc = ORIG_STACK(uint8_t, 0x12);
    uint8_t path_alloc = ORIG_STACK(uint8_t, 0x13);
    uint32_t file_string[4];
    uint32_t folder_string[4];
    uint32_t joined[4];
    uint8_t *layout = self + 0x18;
    uint32_t file_str, folder_str, text, vtable;

    CALL(ScreenObject_Construct, self, 1);
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x14) = 0;
    CALL(AssetList_Construct, layout);
    FIELD(uint32_t, layout, 0) = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, layout + 0x5c);
    FIELD(uint32_t, layout, 0) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, layout, 0x6c) = 0;
    FIELD(uint32_t, layout, 0x78) = 0;
    FIELD(uint32_t, layout, 0x74) = 0;
    FIELD(uint32_t, layout, 0x70) = 0;
    FIELD(uint8_t, layout, 0x7c) = name_alloc;
    CALL(String_Tidy, layout + 0x7c, 0);
    FIELD(uint32_t, layout, 0) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0) = ADDR(DuelEndBanner_Vtable);
    file_str = CALL(String_Construct, file_string, STR(0x5ebd80, "duel/effect/duelend.txt"), &name_alloc);
    folder_str = CALL(String_Construct, folder_string, STR(0x5eb5e0, "Mege/y/"), &path_alloc);
    CALL(String_Concat, joined, folder_str, file_str);
    vtable = FIELD(uint32_t, layout, 0);
    CALL_THIS(FIELD(uint32_t, vtable, 0), layout, joined[0], joined[1], joined[2], joined[3]);
    CALL(String_Tidy, folder_string, 1);
    text = file_string[1];
    if (text != 0) {
        uint8_t users = FIELD(uint8_t, text, -1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            FIELD(uint8_t, text, -1) = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, self, 0xc) = 0xffffffff;
    return (uint32_t)(uintptr_t)self;
}
