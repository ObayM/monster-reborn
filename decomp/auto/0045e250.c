#include "../types/asset_list.h"
#include "../types/help_tip.h"

static void Release_Text(char *text) {
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
}

/* constructor, loads duel/help/help.txt as the pictures */
GAME_FN(0x45e250, THISCALL, uint8_t *, HelpTip_Construct, (HelpTip *self)) {
    Layout *pictures = &self->pictures;
    uint8_t path_alloc = ORIG_STACK(uint8_t, 0x12);
    uint8_t prefix_alloc = ORIG_STACK(uint8_t, 0x13);
    uint32_t path[4] = {0, 0, 0, 0};
    uint32_t prefix[4] = {0, 0, 0, 0};
    uint32_t full[4] = {0, 0, 0, 0};

    CALL(ScreenObject_Construct, self, 1);
    self->time = 0;
    CALL(AssetList_Construct, pictures);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = path_alloc;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->base.vtbl = ADDR(HelpTip_Vtable);
    self->base.layer = 0xf00;

    uint32_t file_string = CALL(String_Construct, path, (const char *)ADDR(HelpTip_HelpFilePath), &path_alloc);
    uint32_t folder_string = CALL(String_Construct, prefix, (const char *)STR(0x5eb5e0, "Mege/y/"), &prefix_alloc);
    CALL(String_Concat, full, folder_string, file_string);
    VCALL(pictures, ASSETLIST_LOAD_FROM_FILE, full[0], full[1], full[2], full[3]);

    Release_Text(((String *)prefix)->text);
    String_Reset((String *)prefix);
    Release_Text(((String *)path)->text);

    Hint_Wanted = -1;
    self->shown = -1;
    return (uint8_t *)self;
}
