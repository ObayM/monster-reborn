#include "../types/attack_display.h"

/* constructor for the duel screen's attack display: builds its layout, shares the number font,
 * registers itself, then loads duel/effect/attack.txt into the layout */
GAME_FN(0x413bc0, THISCALL, uint8_t *, AttackDisplay_Construct, (AttackDisplay *self))
{
    uint8_t alloc_11 = ORIG_STACK(uint8_t, 0x11);
    uint8_t alloc_12 = ORIG_STACK(uint8_t, 0x12);
    uint8_t alloc_13 = ORIG_STACK(uint8_t, 0x13);
    String attackFile = {0};
    String folderPrefix = {0};
    uint32_t fullPath[4] = {0};
    Layout *pictures = &self->pictures;

    CALL(ScreenObject_Construct, self, 1);
    self->state = 0;
    CALL(AssetList_Construct, pictures);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = alloc_11;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->number_vtbl = ADDR(NumberFont_Vtable);

    uint32_t users = NumberFont_Users;
    NumberFont_Users = users + 1;
    if (users == 0) {
        Layout *font = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (font != NULL) {
            CALL(ImageList_Construct, font);
            CALL(Vector_ConstructWithAlloc, &font->name, &alloc_11);
            font->list.vtbl = ADDR(Layout_Vtable);
        }
        NumberFont_Pictures = font;
        CALL(ImageList_LoadGameFile, font, STR(0x5eb7d4, "duel/font/number.txt"));
    }

    self->number_digits = 0;
    self->number_width = 10;
    self->vtbl = ADDR(AttackDisplay_Vtable);
    self->layer = 0x108;
    AttackDisplay_Instance = self;

    uint32_t fileString = CALL(String_Construct, &attackFile, STR(0x5eb7bc, "duel/effect/attack.txt"), &alloc_12);
    uint32_t prefixString = CALL(String_Construct, &folderPrefix, STR(0x5eb5e0, "Mege/y/"), &alloc_13);
    CALL(String_Concat, fullPath, prefixString, fileString);

    VCALL(pictures, 0, fullPath[0], fullPath[1], fullPath[2], fullPath[3]);

    Text_Release(folderPrefix.text);
    String_Reset(&folderPrefix);
    Text_Release(attackFile.text);

    for (int32_t i = 0; i < 3; i++) {
        VCALL(pictures, 8, i, 0xffffffff);
    }

    return (uint8_t *)self;
}
