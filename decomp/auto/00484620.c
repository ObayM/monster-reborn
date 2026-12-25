#include "../types/asset_list.h"
#include "../types/lan_screen.h"
#include "../types/screen.h"

/* Constructs the network screen, its layout and name fields. */
GAME_FN(0x484620, THISCALL, uint32_t, LanScreen_Construct, (LanScreen *self)) {
    Screen *screen = (Screen *)self;
    Layout *pictures = &self->pictures;
    String *player_name = &self->player_name;
    String *host_name = &self->host_name;

    screen->unknown_08 = 0;
    screen->game = 0;
    screen->vtbl = ADDR(Screen_Vtable);

    CALL(AssetList_Construct, (AssetList *)pictures);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);

    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;

    pictures->name.alloc = ORIG_STACK(uint8_t, 0x0f);
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);

    player_name->text = 0;
    player_name->alloc = ORIG_STACK(uint8_t, 0x0f);
    player_name->length = 0;
    player_name->room = 0;

    host_name->text = 0;
    host_name->alloc = ORIG_STACK(uint8_t, 0x0f);
    host_name->length = 0;
    host_name->room = 0;

    CALL(TextInput_Construct, &self->name_input);

    self->games.alloc = ORIG_STACK(uint8_t, 0x0f);
    self->games.first = 0;
    self->games.last = 0;
    self->games.end = 0;

    self->vtbl = ADDR(LanScreen_Vtable);
    return (uint32_t)(uintptr_t)self;
}
