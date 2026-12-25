#include "../types/card_view.h"

/* constructor for the set-card effect: builds a picture path, loads it and picks 8 random ring points around the card */
GAME_FN(0x44efd0, THISCALL, uint8_t *, SetEffect_Construct, (uint8_t *self, uint32_t kind, uint16_t *spot_ptr)) {
    uint8_t empty_alloc = 0;
    uint32_t path[4];
    Layout *pictures = (Layout *)(self + 0x20);
    CardArt *art = (CardArt *)(self + 0xac);

    CALL(ScreenObject_Construct, self, 1);
    FIELD(uint32_t, self, 0x10) = 0;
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

    FIELD(uint32_t, self, 0) = ADDR(SetEffect_Vtable);
    FIELD(uint32_t, self, 0xc) = 0x110;

    uint16_t *spot = spot_ptr;  /* the address of spot_ptr itself goes into String_Construct below, which may write it */
    uint32_t spot_word = *spot;
    uint64_t pos = CALL64(Place_GetScreenPos, spot_word & 1, (spot_word >> 1) & 0x1f, (spot_word >> 6) & 0xff);
    FIELD(uint32_t, self, 0x14) = (uint32_t)pos;
    FIELD(uint32_t, self, 0x18) = (uint32_t)(pos >> 32);
    FIELD(uint16_t, self, 0x1c) = *spot;
    uint32_t is_monster = CALL(Card_IsMonster, kind);
    FIELD(uint8_t, self, 0x1e) = is_monster != 0;

    String file_name, dir_name;
    uint32_t file_string = CALL(String_Construct, &file_name, STR(0x5ebccc, "duel/effect/set.txt"), &spot_ptr);
    uint32_t dir_string = CALL(String_Construct, &dir_name, STR(0x5eb5e0, "Mege/y/"), &empty_alloc);
    CALL(String_Concat, path, dir_string, file_string);
    CALL_THIS(*(uint32_t *)pictures->list.vtbl, pictures, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, &dir_name, 1);
    CALL(String_Tidy, &file_name, 1);

    uint32_t face_mask = (*spot & 0x8000) ? 0xffffffffu : 0;
    CALL(CardArt_SetCard, art, face_mask & kind);

    int32_t angle = 0;
    uint8_t *ring_point = self + 0x108;
    do {
        uint32_t random = CALL(Random_Next, ADDR(Rand_Twister));
        int32_t radius = (int32_t)((random & 0x1f) + 0x10);
        int32_t center_x = FIELD(int32_t, self, 0x14);
        ring_point += 8;
        int32_t index = (angle + ((angle >> 31) & 7)) >> 3;
        angle += 0x200;
        int32_t cosine = Math_Cosines[index & 0x1ff];
        int32_t sine = Math_Cosines[(index - 0x80) & 0x1ff];
        int32_t offset_x = (int32_t)((uint32_t)cosine * (uint32_t)radius) >> 16;
        FIELD(int32_t, ring_point, -0xc) = offset_x + center_x;
        int32_t center_y = FIELD(int32_t, self, 0x18);
        int32_t offset_y = (int32_t)((uint32_t)sine * (uint32_t)radius) >> 16;
        FIELD(int32_t, ring_point, -8) = offset_y + center_y;
    } while (angle < 0x1000);
    return self;
}
