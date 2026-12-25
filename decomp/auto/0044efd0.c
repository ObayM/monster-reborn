#include "../types/asset_list.h"
#include "../types/screen_effect.h"

/* constructor of the set card effect: loads its pictures and picks 8 random points around the card */
GAME_FN(0x44efd0, THISCALL, SetEffect *, SetEffect_Construct, (SetEffect *self, uint32_t kind, CardSpot *spot))
{
    uint8_t empty_alloc = 0;
    uint32_t path[4];
    Layout *pictures = &self->pictures;
    CardArt *art = &self->art;

    CALL(ScreenObject_Construct, self, 1);
    self->effect.time = 0;

    CALL(ImageList_ConstructBase, pictures);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    CALL(Vector_ConstructWithAlloc, &pictures->name, &empty_alloc);
    pictures->list.vtbl = ADDR(Layout_Vtable);

    CALL(CardArt_ConstructBase, art);
    art->card = -1;
    CALL(SharedRef_InitCardPicture, &art->field_turned[0], 0, 0);
    CALL(SharedRef_InitCardPicture, &art->field_turned[1], 0, 0);
    CALL(SharedRef_InitCardPicture, &art->field_turned[2], 0, 0);
    CALL(SharedRef_InitCardPicture, &art->hand, 0, 0);
    CALL(SharedRef_InitCardPicture, &art->hand_turned, 0, 0);

    self->effect.vtbl = ADDR(SetEffect_Vtable);
    self->effect.layer = 0x110;

    uint64_t position = CALL64(Place_GetScreenPos, spot->player, spot->place, spot->index);
    self->x = (uint32_t)position;
    self->y = (uint32_t)(position >> 32);
    self->spot = spot->word;
    self->is_monster = CALL(Card_IsMonster, kind) != 0;

    /* the address of spot itself goes into String_Construct as the allocator, which may write it */
    CardSpot *where = spot;
    String name, folder;
    uint32_t name_string = CALL(String_Construct, &name, STR(0x5ebccc, "duel/effect/set.txt"), &spot);
    uint32_t folder_string = CALL(String_Construct, &folder, STR(0x5eb5e0, "Mege/y/"), &empty_alloc);
    CALL(String_Concat, path, folder_string, name_string);
    VCALL(pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, &folder, 1);
    CALL(String_Tidy, &name, 1);

    CALL(CardArt_SetCard, art, where->face_up ? kind : 0);

    int32_t angle = 0;
    int32_t *point = self->ring[0];
    do {
        int32_t radius = (CALL(Random_Next, ADDR(Rand_Twister)) & 0x1f) + 0x10;
        int32_t center_x = self->x;
        int32_t turn = angle / 8;
        angle += 0x200;
        int32_t cosine = Math_Cosines[turn & 0x1ff];
        int32_t sine = Math_Cosines[(turn - 0x80) & 0x1ff];
        point[0] = ((int32_t)((uint32_t)cosine * (uint32_t)radius) >> 16) + center_x;
        point[1] = ((int32_t)((uint32_t)sine * (uint32_t)radius) >> 16) + self->y;
        point += 2;
    } while (angle < 0x1000);
    return self;
}
