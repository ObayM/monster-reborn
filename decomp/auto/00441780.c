#include "../types/dialogs.h"

/* builds the ritual dialog: its base classes, the text and icons, and it loads its layout file */
GAME_FN(0x441780, THISCALL, uint32_t, RitualDialog_Construct,
        (RitualDialog *self, uint32_t text_id, uint32_t level_count))
{
    uint32_t byval[4];
    uint8_t *gf;
    uint8_t *icons;
    uint8_t *ref;
    uint32_t file_text, prefix_text;
    uint32_t vtbl, load_file;
    uint32_t name[4];
    uint32_t text;
    uint32_t width, extra_height;
    uint8_t users;
    int32_t height, half;

    gf = (uint8_t *)guest_frame();

    FIELD(uint32_t, gf, 0x10) = (uint32_t)self;
    CALL(ScreenObject_Construct, self, 1);

    FIELD(uint32_t, self, 0x00) = ADDR(Popup_Vtable);
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x18) = 0;
    FIELD(uint8_t, self, 0x19) = 0;
    FIELD(uint32_t, self, 0x0c) = 0x700;
    FIELD(uint32_t, self, 0x14) = 0x100;

    FIELD(uint8_t, self, 0x34) = (uint8_t)text_id;
    CALL(String_Tidy, (uint8_t *)self + 0x34, 0);

    CALL(TextStyle_ConstructHolder, (uint8_t *)self + 0x48);
    CALL(Layout_Construct, (uint8_t *)self + 0x5c);

    FIELD(uint32_t, self, 0x00) = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, self, text_id, 0);

    icons = (uint8_t *)self + 0xe8;
    FIELD(uint32_t, gf, 0x48) = (uint32_t)icons;
    CALL(AssetList_Construct, icons);

    FIELD(uint32_t, icons, 0x00) = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, icons + 0x5c);

    FIELD(uint32_t, icons, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, icons, 0x6c) = 0;
    FIELD(uint32_t, icons, 0x78) = 0;
    FIELD(uint32_t, icons, 0x74) = 0;
    FIELD(uint32_t, icons, 0x70) = 0;
    FIELD(uint8_t, icons, 0x7c) = (uint8_t)(uint32_t)icons;
    CALL(String_Tidy, icons + 0x7c, 0);
    FIELD(uint32_t, icons, 0x00) = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0x00) = ADDR(RitualDialog_Vtable);
    FIELD(uint32_t, self, 0x174) = level_count;

    file_text = CALL(String_Construct, gf + 0x28, (const char *)STR(0x5eba84, "duel/dialog/ritualdlg.txt"), gf + 0x48);
    prefix_text = CALL(String_Construct, gf + 0x18, (const char *)STR(0x5eb5e0, "Mege/y/"), gf + 0x4c);

    name[0] = FIELD(uint32_t, (uint8_t *)byval, 0);
    name[1] = FIELD(uint32_t, (uint8_t *)byval, 4);
    name[2] = FIELD(uint32_t, (uint8_t *)byval, 8);
    name[3] = FIELD(uint32_t, (uint8_t *)byval, 12);
    FIELD(uint32_t, gf, 0x14) = (uint32_t)((uint8_t *)byval);
    CALL(String_Concat, (uint32_t)name, prefix_text, file_text);

    vtbl = FIELD(uint32_t, icons, 0);
    load_file = FIELD(uint32_t, (uint8_t *)vtbl, 0);
    CALL_THIS(load_file, icons, name[0], name[1], name[2], name[3]);

    CALL(String_Tidy, gf + 0x18, 1);

    text = FIELD(uint32_t, gf, 0x2c);
    if (text != 0) {
        ref = (uint8_t *)(text - 1);
        users = FIELD(uint8_t, ref, 0);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, ref);
        } else {
            FIELD(uint8_t, ref, 0) = (uint8_t)(users - 1);
        }
    }

    width = FIELD(uint32_t, self, 0x2c);
    extra_height = FIELD(uint32_t, self, 0x30) + 0x28;
    CALL(Dialog_FitSize, self, width, extra_height);

    height = (int32_t)FIELD(uint32_t, self, 0x30);
    half = height / 2;
    FIELD(uint32_t, self, 0x20) =
        FIELD(uint32_t, self, 0x20) + (uint32_t)(-half);

    return (uint32_t)self;
}
