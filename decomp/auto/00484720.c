#include "../types/screen.h"

/* the ending screen: a screen with one Layout of pictures, built on an AssetList */
typedef struct EndingScreen EndingScreen;
struct EndingScreen {
    Screen screen;              /* 0x00 */
    Layout pictures;            /* 0x10  the AssetList base is constructed by AssetList_Construct */
};
_Static_assert(sizeof(EndingScreen) == 0x9c, "EndingScreen layout");
_Static_assert(offsetof(EndingScreen, pictures) == 0x10, "EndingScreen.pictures");

/* sets up the ending screen and zeroes its picture list and layout name */
GAME_FN(0x484720, THISCALL, EndingScreen *, EndingScreen_Construct, (EndingScreen *self)) {
    self->screen.unknown_08 = 0;
    self->screen.game = 0;
    self->screen.vtbl = ADDR(Screen_Vtable);

    CALL(AssetList_Construct, &self->pictures.list);

    uint8_t alloc = ORIG_STACK(uint8_t, 0xf);
    self->pictures.list.images.alloc = alloc;
    self->pictures.list.images.first = NULL;
    self->pictures.list.images.last = NULL;
    self->pictures.list.images.end = NULL;
    self->pictures.list.has_load_options = 0;
    self->pictures.list.load_option_c = 0;
    self->pictures.list.load_option_b = 0;
    self->pictures.list.load_option_a = 0;
    self->pictures.name.alloc = alloc;
    self->pictures.name.text = NULL;
    self->pictures.name.length = 0;
    self->pictures.name.room = 0;
    self->pictures.list.vtbl = ADDR(Layout_Vtable);
    self->screen.vtbl = ADDR(EndingScreen_Vtable);

    return self;
}
