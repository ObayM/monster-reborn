#include "../pictures.h"

/* constructor for a card-list/summon effect object; loads the shared list_card files on first use */
GAME_FN(0x44f630, THISCALL, uint32_t *, SummonEffect_Construct, (uint32_t *self, uint32_t effect, uint16_t *spot)) {
    uint8_t full_alloc = 0, mini_alloc = 0;
    uint32_t list_path[4] = {0, 0, 0, 0};
    uint32_t joined_path[4] = {0, 0, 0, 0};
    uint32_t summon_path[4] = {0, 0, 0, 0};
    uint32_t base_path[4] = {0, 0, 0, 0};
    uint8_t *pictures;
    uint32_t previous_users;
    uint16_t spot_word;
    uint64_t screen_pos;

    CALL(ScreenObject_Construct, self, 1);
    self[4] = 0;
    self[9] = ADDR(CardArt_Vtable);
    previous_users = CardArt_Users;
    CardArt_Users = previous_users + 1;
    if (previous_users == 0) {
        uint32_t *full = (uint32_t *)CALL(Mem_Alloc, 0x8c);
        if (full) {
            CALL(ImageList_Construct, full);
            CALL(Vector_ConstructWithAlloc, (uint8_t *)full + 0x7c, &full_alloc);
            full[0] = ADDR(Layout_Vtable);
        } else {
            full = 0;
        }
        GAME_VAR(uint32_t *, ADDR(CardArt_FullList)) = full;

        uint32_t *mini = (uint32_t *)CALL(Mem_Alloc, 0x8c);
        if (mini) {
            CALL(ImageList_Construct, mini);
            CALL(Vector_ConstructWithAlloc, (uint8_t *)mini + 0x7c, &mini_alloc);
            mini[0] = ADDR(Layout_Vtable);
        } else {
            mini = 0;
        }
        GAME_VAR(uint32_t *, ADDR(CardArt_MiniList)) = mini;

        {
            uint32_t *list = GAME_VAR(uint32_t *, ADDR(CardArt_FullList));
            CALL(String_Construct, list_path, (uint32_t)STR(0x5eb89c, "Mege/card/list_card.txt"), (uint32_t)&mini_alloc);
            CALL_THIS(((uint32_t *)list[0])[0], list, list_path[0], list_path[1], list_path[2], list_path[3]);
        }
        {
            uint32_t *list = GAME_VAR(uint32_t *, ADDR(CardArt_MiniList));
            CALL(String_Construct, list_path, (uint32_t)STR(0x5eb884, "Mege/mini/list_card.txt"), (uint32_t)&mini_alloc);
            CALL_THIS(((uint32_t *)list[0])[0], list, list_path[0], list_path[1], list_path[2], list_path[3]);
        }
        {
            uint32_t *list = GAME_VAR(uint32_t *, ADDR(CardArt_FullList));
            uint32_t *picture = (uint32_t *)CALL(ImageList_Get, list, 0);
            CALL_THIS(((uint32_t *)picture[0])[0x38 / 4], picture, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));
        }
        {
            uint32_t *list = GAME_VAR(uint32_t *, ADDR(CardArt_MiniList));
            uint32_t *picture = (uint32_t *)CALL(ImageList_Get, list, 0);
            CALL_THIS(((uint32_t *)picture[0])[0x38 / 4], picture, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));
        }
    }

    pictures = (uint8_t *)(self + 10);
    CALL(ImageList_ConstructBase, pictures);
    CALL(Vector_Construct, pictures + 0x5c);
    *(uint32_t *)pictures = ADDR(ImageList_Vtable);
    *(uint8_t *)(pictures + 0x6c) = 0;
    *(uint32_t *)(pictures + 0x78) = 0;
    *(uint32_t *)(pictures + 0x74) = 0;
    *(uint32_t *)(pictures + 0x70) = 0;
    *(uint8_t *)(pictures + 0x7c) = (uint8_t)(uint32_t)spot;
    CALL(String_Tidy, pictures + 0x7c, 0);
    *(uint32_t *)pictures = ADDR(Layout_Vtable);
    self[0] = ADDR(SummonEffect_Vtable);
    self[3] = 0x110;
    spot_word = *spot;
    /* returns edx:eax */
    screen_pos = CALL64(Place_GetScreenPos,
                        (uint32_t)(spot_word & 1),
                        (uint32_t)((spot_word >> 1) & 0x1f),
                        (uint32_t)((spot_word >> 6) & 0xff));
    self[5] = (uint32_t)screen_pos;
    self[6] = (uint32_t)(screen_pos >> 32);
    self[8] = effect;
    *(uint16_t *)(self + 7) = *spot;

    uint32_t summon_name = CALL(String_Construct, summon_path, (uint32_t)STR(0x5ebce0, "duel/effect/summon.txt"), (uint32_t)&spot);
    uint32_t base_name = CALL(String_Construct, base_path, (uint32_t)STR(0x5eb5e0, "Mege/y/"), (uint32_t)&effect);
    CALL(String_Concat, joined_path, base_name, summon_name);
    CALL_THIS(((uint32_t *)*(uint32_t *)pictures)[0], pictures, joined_path[0], joined_path[1], joined_path[2], joined_path[3]);
    CALL(String_Tidy, base_path, 1);
    CALL(String_Tidy, summon_path, 1);
    return self;
}
