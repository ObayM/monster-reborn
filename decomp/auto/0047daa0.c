#include "../types/card_album.h"

/* scene list screen init: reset list control, load list/list_scene.txt, clear state fields */
GAME_FN(0x47daa0, THISCALL, uint32_t, CardAlbum_Start, (CardAlbum *self)) {
    uint8_t *game = (uint8_t *)self->game;
    CALL(KeyBindings_IgnoreUntilUpdate, game + 0x410);
    game = (uint8_t *)self->game;
    VCALL(game + 0x248, 0x18);

    ImageList *list = &self->pictures.list;
    CALL(ImageList_LoadGameFile, list, STR(0x5ec700, "list/list_scene.txt"));

    int32_t i = 0;
    int32_t count = (int32_t)VCALL(list, 0x24);
    while (i < count) {
        VCALL(list, 0x8, i, -1);
        i++;
        count = (int32_t)VCALL(list, 0x24);
    }

    self->still_frames = 0;
    self->sparkle_time = 0;
    self->pointed = -9;
    self->opening = 0;
    self->page = -1;
    CALL(CardAlbum_SetPage, self, 0, 1);

    uint8_t *names = (uint8_t *)self->pictures.list.names;
    self->grid_x = FIELD(int32_t, names, 0x4c) / 1000;
    self->grid_y = FIELD(int32_t, names, 0x4c) % 1000;

    CALL(Save_Reload);
    GAME_VAR(uint8_t, 0xa53ccd) |= 0x40;
    self->has_older = CALL(Trunk_HasOlderCards) != 0;
    self->filter = 0;
    CALL(CardAlbum_BuildList, self);
    return CALL(Sound_Play, 0x20000003, 0xf);
}
