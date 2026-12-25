#include "../types/asset_list.h"
#include "../types/game.h"
#include "../types/janken.h"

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

/* Sets up the rock paper scissors screen and its pictures. A network game shows both player names,
 * and a finished match goes straight to the result. */
GAME_FN(0x45e670, THISCALL, void, Janken_Init, (Janken *self)) {
    uint8_t file_alloc, folder_alloc;
    uint32_t file[4], folder[4], path[4];
    String copy;

    CALL(KeyBindings_IgnoreUntilUpdate, ((Game *)self->game)->keys);
    VCALL(&((Game *)self->game)->mouse, 0x18);

    uint32_t file_string = CALL(String_Construct, file, STR(0x5ebefc, "janken/janken.txt"), &file_alloc);
    uint32_t folder_string = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &folder_alloc);
    CALL(String_Concat, path, folder_string, file_string);
    VCALL(&self->pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, folder, 1);
    CALL(String_Tidy, file, 1);

    self->unknown_e8 = 0;
    self->left = 200;
    self->right = 600;
    self->upper_top = 50;
    self->upper_bottom = 250;
    self->lower_top = 350;
    self->lower_bottom = 550;

    Surface *hand = (Surface *)CALL(ImageList_Get, &self->pictures, 0x19);
    VCALL(hand, SURFACE_GET_SIZE, &self->card_width, &self->card_height);

    self->speed = 0;
    uint32_t random = CALL(Random_Next, ADDR(Rand_Twister));
    uint32_t width = self->card_width;
    self->rounds = 0;
    self->their_scroll = ((random % 3 + 5) * width) << 8;
    self->my_scroll = (width * 5) << 8;
    self->other_pick = -1;
    self->pick = -1;
    self->net_stage = 0;
    self->other_requested = -1;
    self->turn_choice = -1;
    self->net_done = 0;
    CALL(Sound_Play, 0x20000002, 0xf);

    int decided = 0;
    uint32_t duel_count = 0;
    uint32_t result = 0;
    if (CALL(Duel_IsMatch)) {
        duel_count = Match_DuelCount;
        if (duel_count > 1) {
            result = GAME_VAR(uint8_t, 0x5f3256 + duel_count);
            if ((int32_t)result > 0 && (int32_t)result <= 2)
                decided = 1;
        }
    }
    if (decided) {
        int32_t card_width = self->card_width;
        int32_t half_gap = (800 - card_width) / 2;
        int32_t scroll = (int32_t)((uint32_t)(card_width * 8 - card_width - half_gap) << 8);
        self->unknown_9c = 400;
        self->result = result - 1 != 0 ? 1 : 2;
        self->my_scroll = scroll;
        self->their_scroll = scroll;
        self->other_pick = 7;
        self->pick = 7;
        uint32_t turn = CALL(Random_Next, ADDR(Rand_Twister));
        self->state = 6;
        self->turn_choice = turn & 1;
    } else {
        if (CALL(Duel_IsNetGame)) {
            uint32_t *name = &Lan_MyNameText;
            uint8_t *font = (uint8_t *)self + 0x184;
            do {
                uint32_t language = CALL(Language_AdjustId, 1);
                CALL(Font_SetFaceByIndex, font, language);
                CALL(Font_SetColor, font, 0xffff);
                CALL(Font_SetShadowColor, font, 0xffffffff);
                CALL(Font_SetWeight, font, 700);
                CALL(Font_SetHeight, font, 18);

                uint32_t text_addr, length, char_index;
                text_addr = ADDR(String_Empty);
                if (*name != 0) text_addr = *name;
                copy.alloc = folder_alloc;
                copy.text = NULL;
                copy.length = 0;
                copy.room = 0;
                length = 0;
                while (((const uint8_t *)text_addr)[length] != 0) length++;
                if ((uint8_t)CALL(String_Reserve, &copy, length, 1) != 0) {
                    for (char_index = 0; char_index < length; char_index++)
                        ((uint8_t *)copy.text)[char_index] = ((const uint8_t *)text_addr)[char_index];
                    CALL(String_SetLength, &copy, length);
                }
                CALL(String_Assign, font, &copy);
                Release_Text(copy.text);
                String_Reset(&copy);
                CALL(TextSprite_Draw, font - 0x80);
                name += 4;
                font += 0xdc;
            } while ((int32_t)name < (int32_t)ADDR(Duel_Version));
        }
        self->state = 0;
    }
    self->timer = 0;
}
