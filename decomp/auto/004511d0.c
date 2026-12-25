#include "../types/asset_list.h"
#include "../types/screen_effect.h"

/* Builds the explosion effect over the card at the spot and plays its sound. */
GAME_FN(0x4511d0, THISCALL, ScreenEffect *, ExplosionEffect_Construct,
        (ScreenEffect *self, uint32_t unused, CardSpot *spot))
{
    (void)unused;
    CALL(ScreenObject_Construct, self, 1);

    Layout *pictures = (Layout *)((uint8_t *)self + 0x20);
    self->time = 0;
    CALL(AssetList_Construct, pictures);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = (uint8_t)(uint32_t)spot;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);

    self->vtbl = ADDR(ExplosionEffect_Vtable);
    self->layer = 0x110;

    uint64_t position = CALL64(Place_GetScreenPos, spot->player, spot->place, spot->index);
    FIELD(uint32_t, self, 0x14) = (uint32_t)position;
    FIELD(uint32_t, self, 0x18) = (uint32_t)(position >> 32);
    FIELD(uint16_t, self, 0x1c) = spot->word;

    String name, folder;
    uint32_t path[4];
    uint32_t name_string = CALL(String_Construct, &name, STR(0x5ebd48, "duel/effect/explosion.txt"), &spot);
    uint32_t folder_string = CALL(String_Construct, &folder, STR(0x5eb5e0, "Mege/y/"), &ORIG_STACK(uint8_t, 0x13));
    CALL(String_Concat, path, folder_string, name_string);
    VCALL(pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);

    char *text = folder.text;
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = (uint8_t)(users - 1);
    }
    text = name.text;
    String_Reset(&folder);
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = (uint8_t)(users - 1);
    }

    CALL(Sound_Play, 0x10000007, 0);
    return self;
}
